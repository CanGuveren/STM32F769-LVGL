/**
 ******************************************************************************
 * @file    stm32f769_lcd.c
 * @brief   DSI/LTDC display driver and LVGL port for STM32F769I-DISCO.
 ******************************************************************************
 * The panel runs in DSI command mode, so it holds its own GRAM and nothing is
 * scanned out automatically. Tear-free updates are built from the panel's TE
 * signal.
 *
 * Double buffering is owned by LVGL: it decides which framebuffer to render
 * into and hands the finished one to this driver from the flush callback. The
 * driver presents it on the next TE and reports completion from the
 * end-of-refresh interrupt.
 ******************************************************************************
 */
#include "main.h" /* FB0_ADDRESS, FB1_ADDRESS */
#include "stm32f769_lcd.h"
#include "lvgl.h" /* the LVGL port lives in this file */
#include "otm8009a.h"
#include "FreeRTOS.h"
#include "semphr.h"

/* CASET payload per band: XS[15:0] followed by XE[15:0]. */
static const uint8_t pZoneCol[LCD_ZONES][4] =
{
	{0x00, 0x00, 0x01, 0x8F},
	{0x01, 0x90, 0x03, 0x1F}
};

/* PASET payload: full panel height (0 .. LCD_PANEL_HEIGHT-1), sent once. */
static const uint8_t pZonePage[4] =
{
    0x00U,
	0x00U,
	(uint8_t)((LCD_PANEL_HEIGHT - 1U) >> 8),
    (uint8_t)((LCD_PANEL_HEIGHT - 1U) & 0x00FFU)
};

/* WRTESCN payload: first scan line of the panel. */
static const uint8_t pSyncLeft[2] = {(uint8_t)(LCD_SCAN_START_LINE >> 8), (uint8_t)(LCD_SCAN_START_LINE & 0x00FFU)};

static volatile uint8_t  LCD_ActiveZone = LCD_ZONES;
static volatile uint8_t  LCD_RefreshReq = 0U;
static volatile uint32_t LCD_FrontFB    = (uint32_t)FB0_ADDRESS;
static volatile uint32_t LCD_PendingFB  = (uint32_t)FB0_ADDRESS;
static lv_display_t *lcdDisp = NULL;
static SemaphoreHandle_t lcdDispSemaphore = NULL;
static uint8_t lcdFlushPending = 0U;
static uint8_t lcdDisplayOn = 0U; /* DISPON sent once after the first frame. */

/* -------------------------------------------------------------------------- */
/* HAL handles (also referenced from stm32f7xx_it.c and otm8009a.c)           */
/* -------------------------------------------------------------------------- */

DMA2D_HandleTypeDef hdma2d;
DSI_HandleTypeDef hdsi;
LTDC_HandleTypeDef hltdc;

/* -------------------------------------------------------------------------- */
/* DSI                                                                        */
/* -------------------------------------------------------------------------- */

/* Select low-power (1) or high-speed (0) transmission for every DSI command
 * type. The panel is woken up in LP mode; normal operation runs in HS. */
static void LCD_DSI_SetCommandMode(uint8_t lowPower) {
  DSI_LPCmdTypeDef lpCmd = {0U};

  lpCmd.LPGenShortWriteNoP  = lowPower ? DSI_LP_GSW0P_ENABLE : DSI_LP_GSW0P_DISABLE;
  lpCmd.LPGenShortWriteOneP = lowPower ? DSI_LP_GSW1P_ENABLE : DSI_LP_GSW1P_DISABLE;
  lpCmd.LPGenShortWriteTwoP = lowPower ? DSI_LP_GSW2P_ENABLE : DSI_LP_GSW2P_DISABLE;
  lpCmd.LPGenShortReadNoP   = lowPower ? DSI_LP_GSR0P_ENABLE : DSI_LP_GSR0P_DISABLE;
  lpCmd.LPGenShortReadOneP 	= lowPower ? DSI_LP_GSR1P_ENABLE : DSI_LP_GSR1P_DISABLE;
  lpCmd.LPGenShortReadTwoP 	= lowPower ? DSI_LP_GSR2P_ENABLE : DSI_LP_GSR2P_DISABLE;
  lpCmd.LPGenLongWrite 		= lowPower ? DSI_LP_GLW_ENABLE : DSI_LP_GLW_DISABLE;
  lpCmd.LPDcsShortWriteNoP 	= lowPower ? DSI_LP_DSW0P_ENABLE : DSI_LP_DSW0P_DISABLE;
  lpCmd.LPDcsShortWriteOneP = lowPower ? DSI_LP_DSW1P_ENABLE : DSI_LP_DSW1P_DISABLE;
  lpCmd.LPDcsShortReadNoP 	= lowPower ? DSI_LP_DSR0P_ENABLE : DSI_LP_DSR0P_DISABLE;
  lpCmd.LPDcsLongWrite 		= lowPower ? DSI_LP_DLW_ENABLE : DSI_LP_DLW_DISABLE;
  lpCmd.LPMaxReadPacket 	= lowPower ? DSI_LP_MRDP_ENABLE : DSI_LP_MRDP_DISABLE;
  lpCmd.AcknowledgeRequest 	= lowPower ? DSI_ACKNOWLEDGE_ENABLE : DSI_ACKNOWLEDGE_DISABLE;

  HAL_DSI_ConfigCommand(&hdsi, &lpCmd);
}

/* The OTM8009A component leaves DSI_IO_WriteCmd weak and empty. This strong definition overrides it. */
void DSI_IO_WriteCmd(uint32_t NbrParams, uint8_t *pParams) {
  if (NbrParams <= 1U)
  {
    HAL_DSI_ShortWrite(&hdsi, 0U, DSI_DCS_SHORT_PKT_WRITE_P1, pParams[0U], pParams[1U]);
  }
  else
  {
    HAL_DSI_LongWrite(&hdsi, 0U, DSI_DCS_LONG_PKT_WRITE, NbrParams, pParams[NbrParams], pParams);
  }
}

/* DSI host setup: PLL, PHY HS<->LP timings, flow control and adapted command mode. */
static void LCD_DSI_Init(void) {
  DSI_PLLInitTypeDef PLLInit = {0U};
  DSI_HOST_TimeoutTypeDef HostTimeouts = {0U};
  DSI_PHY_TimerTypeDef PhyTimings = {0U};
  DSI_CmdCfgTypeDef CmdCfg = {0U};

  hdsi.Instance = DSI;
  hdsi.Init.AutomaticClockLaneControl = DSI_AUTO_CLK_LANE_CTRL_DISABLE;
  hdsi.Init.TXEscapeCkdiv = 4U;
  hdsi.Init.NumberOfLanes = DSI_TWO_DATA_LANES;
  PLLInit.PLLNDIV = 100U;
  PLLInit.PLLIDF = DSI_PLL_IN_DIV5;
  PLLInit.PLLODF = DSI_PLL_OUT_DIV1;
  if (HAL_DSI_Init(&hdsi, &PLLInit) != HAL_OK) {
    Error_Handler();
  }
  HostTimeouts.TimeoutCkdiv = 1U;
  HostTimeouts.HighSpeedTransmissionTimeout = 0U;
  HostTimeouts.LowPowerReceptionTimeout = 0U;
  HostTimeouts.HighSpeedReadTimeout = 0U;
  HostTimeouts.LowPowerReadTimeout = 0U;
  HostTimeouts.HighSpeedWriteTimeout = 0U;
  HostTimeouts.HighSpeedWritePrespMode = DSI_HS_PM_DISABLE;
  HostTimeouts.LowPowerWriteTimeout = 0U;
  HostTimeouts.BTATimeout = 0U;
  if (HAL_DSI_ConfigHostTimeouts(&hdsi, &HostTimeouts) != HAL_OK) {
    Error_Handler();
  }
  /* PHY HS<->LP timings (lane byte clock cycles). */
  PhyTimings.ClockLaneHS2LPTime = 35U;
  PhyTimings.ClockLaneLP2HSTime = 35U;
  PhyTimings.DataLaneHS2LPTime = 35U;
  PhyTimings.DataLaneLP2HSTime = 35U;
  PhyTimings.DataLaneMaxReadTime = 0U;
  PhyTimings.StopWaitTime = 10U;
  if (HAL_DSI_ConfigPhyTimer(&hdsi, &PhyTimings) != HAL_OK) {
    Error_Handler();
  }
  if (HAL_DSI_ConfigFlowControl(&hdsi, DSI_FLOW_CONTROL_BTA) != HAL_OK) {
    Error_Handler();
  }
  if (HAL_DSI_SetLowPowerRXFilter(&hdsi, 10000U) != HAL_OK) {
    Error_Handler();
  }
  if (HAL_DSI_ConfigErrorMonitor(&hdsi, HAL_DSI_ERROR_NONE) != HAL_OK) {
    Error_Handler();
  }
  /* Default to high-speed commands; LCD_Init() switches to LP for the panel
   * wake-up sequence and back to HS afterwards. */
  LCD_DSI_SetCommandMode(0U);

  CmdCfg.VirtualChannelID = 0U;
  CmdCfg.ColorCoding = DSI_RGB888;
  CmdCfg.CommandSize = LCD_ZONE_WIDTH; /* one band width */
  CmdCfg.TearingEffectSource = DSI_TE_EXTERNAL;
  CmdCfg.TearingEffectPolarity = DSI_TE_RISING_EDGE;
  CmdCfg.HSPolarity = DSI_HSYNC_ACTIVE_HIGH;
  CmdCfg.VSPolarity = DSI_VSYNC_ACTIVE_HIGH;
  CmdCfg.DEPolarity = DSI_DATA_ENABLE_ACTIVE_HIGH;
  CmdCfg.VSyncPol = DSI_VSYNC_FALLING;
  CmdCfg.AutomaticRefresh = DSI_AR_DISABLE;
  CmdCfg.TEAcknowledgeRequest = DSI_TE_ACKNOWLEDGE_ENABLE;
  if (HAL_DSI_ConfigAdaptedCommandMode(&hdsi, &CmdCfg) != HAL_OK) {
    Error_Handler();
  }
  if (HAL_DSI_SetGenericVCID(&hdsi, 0U) != HAL_OK) {
    Error_Handler();
  }
}

/* -------------------------------------------------------------------------- */
/* LTDC                                                                       */
/* -------------------------------------------------------------------------- */

/* LTDC layer sized to one band; it only feeds the DSI host (the panel keeps
 * its own GRAM). The stride stays the full panel width. */
static void LCD_LTDC_Init(void) {
  LTDC_LayerCfgTypeDef pLayerCfg = {0U};

  hltdc.Instance = LTDC;
  hltdc.Init.HSPolarity = LTDC_HSPOLARITY_AL;
  hltdc.Init.VSPolarity = LTDC_VSPOLARITY_AL;
  hltdc.Init.DEPolarity = LTDC_DEPOLARITY_AL;
  hltdc.Init.PCPolarity = LTDC_PCPOLARITY_IPC;
  /* Panel timings; active window is one band, stride is full width. */
  hltdc.Init.HorizontalSync = 1U;      /* HSYNC              */
  hltdc.Init.VerticalSync = 2U;      /* VSYNC              */
  hltdc.Init.AccumulatedHBP = 1U + 15U; /* HSYNC + HBP = 16   */
  hltdc.Init.AccumulatedVBP = 2U + 34U; /* VSYNC + VBP = 36   */
  hltdc.Init.AccumulatedActiveW = 1U + 15U + LCD_ZONE_WIDTH;   		/* + 400 = 416 */
  hltdc.Init.AccumulatedActiveH = 2U + 34U + LCD_PANEL_HEIGHT; 		/* + 480 = 516 */
  hltdc.Init.TotalWidth = 1U + 15U + LCD_ZONE_WIDTH + 16U;     /* + HFP = 432 */
  hltdc.Init.TotalHeigh = 2U + 34U + LCD_PANEL_HEIGHT + 34U;   /* + VFP = 550 */
  hltdc.Init.Backcolor.Blue = 0U;
  hltdc.Init.Backcolor.Green = 0U;
  hltdc.Init.Backcolor.Red = 0U;

  if (HAL_LTDC_Init(&hltdc) != HAL_OK) {
    Error_Handler();
  }
  pLayerCfg.WindowX0 = 0U;
  pLayerCfg.WindowX1 = LCD_ZONE_WIDTH;
  pLayerCfg.WindowY0 = 0U;
  pLayerCfg.WindowY1 = LCD_PANEL_HEIGHT;
  pLayerCfg.PixelFormat = LTDC_PIXEL_FORMAT_ARGB8888;
  pLayerCfg.Alpha = 255U;
  pLayerCfg.Alpha0 = 0U;
  pLayerCfg.BlendingFactor1 = LTDC_BLENDING_FACTOR1_CA;
  pLayerCfg.BlendingFactor2 = LTDC_BLENDING_FACTOR2_CA;
  pLayerCfg.FBStartAdress = FB0_ADDRESS;
  pLayerCfg.ImageWidth = LCD_PANEL_WIDTH;
  pLayerCfg.ImageHeight = LCD_PANEL_HEIGHT;
  pLayerCfg.Backcolor.Blue = 0U;
  pLayerCfg.Backcolor.Green = 0U;
  pLayerCfg.Backcolor.Red = 0U;

  if (HAL_LTDC_ConfigLayer(&hltdc, &pLayerCfg, 0U) != HAL_OK) {
    Error_Handler();
  }
}

/* -------------------------------------------------------------------------- */
/* DMA2D                                                                      */
/* -------------------------------------------------------------------------- */

/* Only configures the HAL handle so that HAL_DMA2D_MspInit() enables the DMA2D
 * clock and IRQ. Mode/format are rewritten by LVGL before every transfer. */
static void LCD_DMA2D_Init(void) {
  hdma2d.Instance = DMA2D;
  hdma2d.Init.Mode = DMA2D_R2M;
  hdma2d.Init.ColorMode = DMA2D_OUTPUT_ARGB8888;
  hdma2d.Init.OutputOffset = 0U;

  if (HAL_DMA2D_Init(&hdma2d) != HAL_OK) {
    Error_Handler();
  }
}

static void LCD_Reset(void) {
  GPIO_InitTypeDef GPIO_InitStruct = {0U};

  __HAL_RCC_GPIOJ_CLK_ENABLE();

  /* Configure GPIO pin : PJ15 (LCD XRES) */
  GPIO_InitStruct.Pin = GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOJ, &GPIO_InitStruct);

  HAL_GPIO_WritePin(GPIOJ, GPIO_PIN_15, GPIO_PIN_RESET); /* Activate XRES active low  */
  HAL_Delay(20U);
  HAL_GPIO_WritePin(GPIOJ, GPIO_PIN_15, GPIO_PIN_SET); /* Deactivate XRES */
  HAL_Delay(10U); /* Wait for 10ms after releasing XRES before sending commands */
}

/* full-height PASET, scan line, TE on and initial CASET(0) */
static void LCD_ZoneInit(void)
{
  HAL_DSI_LongWrite(&hdsi, 0U, DSI_DCS_LONG_PKT_WRITE, sizeof(pZonePage), OTM8009A_CMD_PASET, pZonePage);
  HAL_DSI_LongWrite(&hdsi, 0U, DSI_DCS_LONG_PKT_WRITE, 2U, OTM8009A_CMD_WRTESCN, pSyncLeft);
  HAL_DSI_ShortWrite(&hdsi, 0U, DSI_DCS_SHORT_PKT_WRITE_P1, OTM8009A_CMD_TEEON, OTM8009A_TEEON_TELOM_VBLANKING_INFO_ONLY);
  HAL_DSI_LongWrite(&hdsi, 0U, DSI_DCS_LONG_PKT_WRITE, 4U, OTM8009A_CMD_CASET, pZoneCol[0U]);
}

/* LVGL finished a frame: hand the new front buffer to the TE handler. */
static void LCD_RequestRefresh(const void *framebuffer)
{
  LCD_PendingFB = (uint32_t)framebuffer;
  LCD_RefreshReq = 1U;
}

static void LCD_FlushWait(lv_display_t *disp)
{
  LV_UNUSED(disp);

  if (lcdFlushPending == 0U)
  {
	  xSemaphoreTake(lcdDispSemaphore, pdMS_TO_TICKS(100));
  }
}

/* LVGL flush callback. */
static void LCD_Flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
  LV_UNUSED(area);

  if (lv_display_flush_is_last(disp))
  {
	lcdFlushPending = 0U;
    __DSB();
    LCD_RequestRefresh(px_map);
  }
  else
  {
	lcdFlushPending = 1U;
  }
}


/* Turn the panel off with a DCS DISPOFF command. */
static void LCD_DisplayOff(void)
{
  HAL_DSI_ShortWrite(&hdsi, 0U, DSI_DCS_SHORT_PKT_WRITE_P1, OTM8009A_CMD_DISPOFF, 0x00U);
}

/* Turn the panel on with a DCS DISPON command. */
static void LCD_DisplayOn(void)
{
  HAL_DSI_ShortWrite(&hdsi, 0U, DSI_DCS_SHORT_PKT_WRITE_P1, OTM8009A_CMD_DISPON, 0x00U);
}

/* Full display bring-up. */
void LCD_Init(void)
{
  LCD_Reset();
  LCD_LTDC_Init();
  LCD_DSI_Init();
  LCD_DMA2D_Init();

  LCD_DSI_SetCommandMode(1U); /* Start the host, wake the panel up in LP command mode, then back to HS. */
  HAL_DSI_Start(&hdsi);
  OTM8009A_Init(OTM8009A_FORMAT_RGB888, OTM8009A_ORIENTATION_LANDSCAPE);
  LCD_DSI_SetCommandMode(0U);
  LCD_DisplayOff();
  lcdDisplayOn = 0U;
  LCD_ZoneInit();

  lv_init();
  lv_tick_set_cb(HAL_GetTick);

  lcdDispSemaphore = xSemaphoreCreateBinary();
  if (lcdDispSemaphore == NULL)
  {
	  Error_Handler();
  }

  lcdDisp = lv_display_create(LCD_PANEL_WIDTH, LCD_PANEL_HEIGHT);
  lv_display_set_color_format(lcdDisp, LV_COLOR_FORMAT_ARGB8888); /* Same as LTDC config. */
  lv_display_set_flush_cb(lcdDisp, LCD_Flush);
  lv_display_set_flush_wait_cb(lcdDisp, LCD_FlushWait);
  lv_display_set_buffers(lcdDisp, (void *)FB0_ADDRESS, (void *)FB1_ADDRESS, (uint32_t)LCD_BYTES_PER_PIXEL * LCD_PANEL_WIDTH * LCD_PANEL_HEIGHT, LV_DISPLAY_RENDER_MODE_DIRECT);
}

/* Point LTDC at one band, set the panel column window (CASET), and start
 * the transfer. Shared by the TE and end-of-refresh handlers. */
static void LCD_RefreshZone(uint8_t zone)
{
  __HAL_DSI_WRAPPER_DISABLE(&hdsi);
  LTDC_LAYER(&hltdc, 0U)->CFBAR = LCD_FrontFB + ((uint32_t)zone * LCD_ZONE_WIDTH * LCD_BYTES_PER_PIXEL);
  __HAL_LTDC_RELOAD_IMMEDIATE_CONFIG(&hltdc);
  __HAL_DSI_WRAPPER_ENABLE(&hdsi);
  HAL_DSI_LongWrite(&hdsi, 0U, DSI_DCS_LONG_PKT_WRITE, 4U, OTM8009A_CMD_CASET, pZoneCol[zone]);
  LCD_ActiveZone = zone;     /* Band currently in flight; LCD_ZONES = idle. */
  HAL_DSI_Refresh(&hdsi);
}

/* TE: swap to the pending buffer and present band 0 of the new frame. */
void HAL_DSI_TearingEffectCallback(DSI_HandleTypeDef *hdsi)
{
  (void)hdsi; /* HAL signature; global hdsi is used by the helpers. */

  if (LCD_RefreshReq != 0U)
  {
    LCD_FrontFB = LCD_PendingFB;
    LCD_RefreshZone(0U);
    LCD_RefreshReq = 0U;
  }
}

/* End of a band: push the next band, or finish the frame and release LVGL
 * once every band has been sent. */
void HAL_DSI_EndOfRefreshCallback(DSI_HandleTypeDef *hdsi) {
  (void)hdsi; /* HAL signature; global hdsi is used by the helpers. */

  if (LCD_ActiveZone >= LCD_ZONES) /* Spurious end-of-refresh. */
  {
    return;
  }

  LCD_ActiveZone++;
  if (LCD_ActiveZone < LCD_ZONES) {
    LCD_RefreshZone(LCD_ActiveZone);
    return;
  }

  LCD_ActiveZone = LCD_ZONES; /* Idle: the next TE starts a new frame. */

  if (lcdDisplayOn == 0U)
  {
    LCD_DisplayOn();
    lcdDisplayOn = 1U;
  }

  if (lcdDispSemaphore != NULL)
  {
    BaseType_t higher_prio_woken = pdFALSE;
    xSemaphoreGiveFromISR(lcdDispSemaphore, &higher_prio_woken);
    portYIELD_FROM_ISR(higher_prio_woken);
  }
}
