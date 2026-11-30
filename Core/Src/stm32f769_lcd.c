/**
 ******************************************************************************
 * @file    stm32f769_lcd.c
 * @brief   DSI/LTDC display driver and LVGL port for STM32F769I-DISCO.
 ******************************************************************************
 * The panel runs in DSI command mode, so it holds its own GRAM and nothing is
 * scanned out automatically. Tear-free updates are built from the panel's TE
 * signal (see the block comment below).
 *
 * Double buffering is owned by LVGL: it decides which framebuffer to render
 * into and hands the finished one to this driver from the flush callback. The
 * driver presents it on the next TE and reports completion from the
 * end-of-refresh interrupt.
 ******************************************************************************
 */

#include "stm32f769_lcd.h"
#include "lvgl.h" /* the LVGL port lives in this file */
#include "main.h" /* FB0_ADDRESS, FB1_ADDRESS */
#include "otm8009a.h"

/* -------------------------------------------------------------------------- */
/* Private state                                                              */
/* -------------------------------------------------------------------------- */

/* CASET payload per band: XS[15:0] followed by XE[15:0]. */
static uint8_t pZoneCol[LCD_ZONES][4];

/* PASET payload: full panel height (0 .. LCD_PANEL_HEIGHT-1), sent once. */
static const uint8_t pZonePage[4] = {
    0x00U, 0x00U, (uint8_t)((LCD_PANEL_HEIGHT - 1U) >> 8),
    (uint8_t)((LCD_PANEL_HEIGHT - 1U) & 0x00FFU)};

/* WRTESCN payload: first scan line of the panel. */
static const uint8_t pSyncLeft[2] = {(uint8_t)(LCD_SCAN_START_LINE >> 8),
                                     (uint8_t)(LCD_SCAN_START_LINE & 0x00FFU)};

static volatile uint8_t LCD_ActiveZone =
    LCD_ZONES; /* Band being pushed; LCD_ZONES means idle. */
static volatile uint8_t LCD_RefreshReq =
    0U; /* A finished frame is waiting for the next TE. */
static volatile uint32_t LCD_FrontFB =
    (uint32_t)FB0_ADDRESS; /* Buffer currently scanned out. */
static volatile uint32_t LCD_PendingFB =
    (uint32_t)FB0_ADDRESS;          /* Buffer handed over by LVGL. */
static lv_display_t *s_disp = NULL; /* LVGL display bound to this panel. */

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
  DSI_LPCmdTypeDef lpCmd = {0};

  lpCmd.LPGenShortWriteNoP =
      lowPower ? DSI_LP_GSW0P_ENABLE : DSI_LP_GSW0P_DISABLE;
  lpCmd.LPGenShortWriteOneP =
      lowPower ? DSI_LP_GSW1P_ENABLE : DSI_LP_GSW1P_DISABLE;
  lpCmd.LPGenShortWriteTwoP =
      lowPower ? DSI_LP_GSW2P_ENABLE : DSI_LP_GSW2P_DISABLE;
  lpCmd.LPGenShortReadNoP =
      lowPower ? DSI_LP_GSR0P_ENABLE : DSI_LP_GSR0P_DISABLE;
  lpCmd.LPGenShortReadOneP =
      lowPower ? DSI_LP_GSR1P_ENABLE : DSI_LP_GSR1P_DISABLE;
  lpCmd.LPGenShortReadTwoP =
      lowPower ? DSI_LP_GSR2P_ENABLE : DSI_LP_GSR2P_DISABLE;
  lpCmd.LPGenLongWrite = lowPower ? DSI_LP_GLW_ENABLE : DSI_LP_GLW_DISABLE;
  lpCmd.LPDcsShortWriteNoP =
      lowPower ? DSI_LP_DSW0P_ENABLE : DSI_LP_DSW0P_DISABLE;
  lpCmd.LPDcsShortWriteOneP =
      lowPower ? DSI_LP_DSW1P_ENABLE : DSI_LP_DSW1P_DISABLE;
  lpCmd.LPDcsShortReadNoP =
      lowPower ? DSI_LP_DSR0P_ENABLE : DSI_LP_DSR0P_DISABLE;
  lpCmd.LPDcsLongWrite = lowPower ? DSI_LP_DLW_ENABLE : DSI_LP_DLW_DISABLE;
  lpCmd.LPMaxReadPacket = lowPower ? DSI_LP_MRDP_ENABLE : DSI_LP_MRDP_DISABLE;
  lpCmd.AcknowledgeRequest =
      lowPower ? DSI_ACKNOWLEDGE_ENABLE : DSI_ACKNOWLEDGE_DISABLE;

  HAL_DSI_ConfigCommand(&hdsi, &lpCmd);
}

/* The OTM8009A component leaves DSI_IO_WriteCmd weak and empty: it cannot know
 * which DSI handle the board uses. This strong definition overrides it. */
void DSI_IO_WriteCmd(uint32_t NbrParams, uint8_t *pParams) {
  if (NbrParams <= 1U) {
    HAL_DSI_ShortWrite(&hdsi, 0, DSI_DCS_SHORT_PKT_WRITE_P1, pParams[0],
                       pParams[1]);
  } else {
    HAL_DSI_LongWrite(&hdsi, 0, DSI_DCS_LONG_PKT_WRITE, NbrParams,
                      pParams[NbrParams], pParams);
  }
}

/* DSI host setup: PLL, PHY HS<->LP timings, flow control and adapted command
 * mode (one band per packet, external TE). Must run before HAL_DSI_Start(). */
static void LCD_DSI_Init(void) {
  DSI_PLLInitTypeDef PLLInit = {0};
  DSI_HOST_TimeoutTypeDef HostTimeouts = {0};
  DSI_PHY_TimerTypeDef PhyTimings = {0};
  DSI_CmdCfgTypeDef CmdCfg = {0};

  hdsi.Instance = DSI;
  hdsi.Init.AutomaticClockLaneControl = DSI_AUTO_CLK_LANE_CTRL_DISABLE;
  hdsi.Init.TXEscapeCkdiv = 4;
  hdsi.Init.NumberOfLanes = DSI_TWO_DATA_LANES;
  PLLInit.PLLNDIV = 100;
  PLLInit.PLLIDF = DSI_PLL_IN_DIV5;
  PLLInit.PLLODF = DSI_PLL_OUT_DIV1;
  if (HAL_DSI_Init(&hdsi, &PLLInit) != HAL_OK) {
    Error_Handler();
  }
  HostTimeouts.TimeoutCkdiv = 1;
  HostTimeouts.HighSpeedTransmissionTimeout = 0;
  HostTimeouts.LowPowerReceptionTimeout = 0;
  HostTimeouts.HighSpeedReadTimeout = 0;
  HostTimeouts.LowPowerReadTimeout = 0;
  HostTimeouts.HighSpeedWriteTimeout = 0;
  HostTimeouts.HighSpeedWritePrespMode = DSI_HS_PM_DISABLE;
  HostTimeouts.LowPowerWriteTimeout = 0;
  HostTimeouts.BTATimeout = 0;
  if (HAL_DSI_ConfigHostTimeouts(&hdsi, &HostTimeouts) != HAL_OK) {
    Error_Handler();
  }
  /* PHY HS<->LP timings (lane byte clock cycles). */
  PhyTimings.ClockLaneHS2LPTime = 35;
  PhyTimings.ClockLaneLP2HSTime = 35;
  PhyTimings.DataLaneHS2LPTime = 35;
  PhyTimings.DataLaneLP2HSTime = 35;
  PhyTimings.DataLaneMaxReadTime = 0;
  PhyTimings.StopWaitTime = 10;
  if (HAL_DSI_ConfigPhyTimer(&hdsi, &PhyTimings) != HAL_OK) {
    Error_Handler();
  }
  if (HAL_DSI_ConfigFlowControl(&hdsi, DSI_FLOW_CONTROL_BTA) != HAL_OK) {
    Error_Handler();
  }
  if (HAL_DSI_SetLowPowerRXFilter(&hdsi, 10000) != HAL_OK) {
    Error_Handler();
  }
  if (HAL_DSI_ConfigErrorMonitor(&hdsi, HAL_DSI_ERROR_NONE) != HAL_OK) {
    Error_Handler();
  }
  /* Default to high-speed commands; LCD_Init() switches to LP for the panel
   * wake-up sequence and back to HS afterwards. */
  LCD_DSI_SetCommandMode(0U);

  CmdCfg.VirtualChannelID = 0;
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
  if (HAL_DSI_SetGenericVCID(&hdsi, 0) != HAL_OK) {
    Error_Handler();
  }
}

/* -------------------------------------------------------------------------- */
/* LTDC                                                                       */
/* -------------------------------------------------------------------------- */

/* LTDC layer sized to one band; it only feeds the DSI host (the panel keeps
 * its own GRAM). The stride stays the full panel width. */
static void LCD_LTDC_Init(void) {
  LTDC_LayerCfgTypeDef pLayerCfg = {0};

  hltdc.Instance = LTDC;
  hltdc.Init.HSPolarity = LTDC_HSPOLARITY_AL;
  hltdc.Init.VSPolarity = LTDC_VSPOLARITY_AL;
  hltdc.Init.DEPolarity = LTDC_DEPOLARITY_AL;
  hltdc.Init.PCPolarity = LTDC_PCPOLARITY_IPC;
  /* Panel timings; active window is one band, stride is full width. */
  hltdc.Init.HorizontalSync = 1;      /* HSYNC              */
  hltdc.Init.VerticalSync = 2;        /* VSYNC              */
  hltdc.Init.AccumulatedHBP = 1 + 15; /* HSYNC + HBP = 16   */
  hltdc.Init.AccumulatedVBP = 2 + 34; /* VSYNC + VBP = 36   */
  hltdc.Init.AccumulatedActiveW = 1 + 15 + LCD_ZONE_WIDTH;   /* + 400 = 416 */
  hltdc.Init.AccumulatedActiveH = 2 + 34 + LCD_PANEL_HEIGHT; /* + 480 = 516 */
  hltdc.Init.TotalWidth = 1 + 15 + LCD_ZONE_WIDTH + 16;      /* + HFP = 432 */
  hltdc.Init.TotalHeigh = 2 + 34 + LCD_PANEL_HEIGHT + 34;    /* + VFP = 550 */
  hltdc.Init.Backcolor.Blue = 0;
  hltdc.Init.Backcolor.Green = 0;
  hltdc.Init.Backcolor.Red = 0;
  if (HAL_LTDC_Init(&hltdc) != HAL_OK) {
    Error_Handler();
  }
  pLayerCfg.WindowX0 = 0;
  pLayerCfg.WindowX1 = LCD_ZONE_WIDTH; /* one band */
  pLayerCfg.WindowY0 = 0;
  pLayerCfg.WindowY1 = LCD_PANEL_HEIGHT;
  pLayerCfg.PixelFormat = LTDC_PIXEL_FORMAT_ARGB8888;
  pLayerCfg.Alpha = 255;
  pLayerCfg.Alpha0 = 0;
  pLayerCfg.BlendingFactor1 = LTDC_BLENDING_FACTOR1_CA;
  pLayerCfg.BlendingFactor2 = LTDC_BLENDING_FACTOR2_CA;
  pLayerCfg.FBStartAdress = FB0_ADDRESS;
  pLayerCfg.ImageWidth = LCD_PANEL_WIDTH; /* line stride */
  pLayerCfg.ImageHeight = LCD_PANEL_HEIGHT;
  pLayerCfg.Backcolor.Blue = 0;
  pLayerCfg.Backcolor.Green = 0;
  pLayerCfg.Backcolor.Red = 0;
  if (HAL_LTDC_ConfigLayer(&hltdc, &pLayerCfg, 0) != HAL_OK) {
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
  hdma2d.Init.OutputOffset = 0;
  if (HAL_DMA2D_Init(&hdma2d) != HAL_OK) {
    Error_Handler();
  }
}

/* -------------------------------------------------------------------------- */
/* LCD GPIO */
/* -------------------------------------------------------------------------- */

static void LCD_Reset(void) {
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOJ_CLK_ENABLE();

  /*Configure GPIO pin : PJ15 (LCD XRES) */
  GPIO_InitStruct.Pin = GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOJ, &GPIO_InitStruct);

  HAL_GPIO_WritePin(GPIOJ, GPIO_PIN_15,
                    GPIO_PIN_RESET); // Activate XRES active low
  HAL_Delay(20);                     // 20ms delay
  HAL_GPIO_WritePin(GPIOJ, GPIO_PIN_15, GPIO_PIN_SET); /* Deactivate XRES */
  HAL_Delay(
      10); // Wait for 10ms after releasing XRES before sending commands */
}

/* -------------------------------------------------------------------------- */
/* Band layout and DSI updates                                                */
/* -------------------------------------------------------------------------- */

/* Precompute the CASET payload (start/end column) of every band. */
static void LCD_BuildZoneCols(void) {
  uint8_t i;

  for (i = 0U; i < LCD_ZONES; i++) {
    uint16_t xs = (uint16_t)((uint16_t)i * LCD_ZONE_WIDTH);
    uint16_t xe = (uint16_t)(xs + LCD_ZONE_WIDTH - 1U);

    pZoneCol[i][0] = (uint8_t)(xs >> 8);
    pZoneCol[i][1] = (uint8_t)(xs & 0xFFU);
    pZoneCol[i][2] = (uint8_t)(xe >> 8);
    pZoneCol[i][3] = (uint8_t)(xe & 0xFFU);
  }
}

/* Point the panel's column window at the given band (CASET). */
static void LCD_SetUpdateRegion(uint8_t zone) {
  HAL_DSI_LongWrite(&hdsi, 0, DSI_DCS_LONG_PKT_WRITE, 4U, OTM8009A_CMD_CASET, pZoneCol[zone]);
}

/* One-time panel geometry: full-height PASET, scan line, TE on, front buffer
 * and the first band window. */
static void LCD_ZoneInit(void) {
  LCD_BuildZoneCols();

  HAL_DSI_LongWrite(&hdsi, 0, DSI_DCS_LONG_PKT_WRITE, sizeof(pZonePage),
                    OTM8009A_CMD_PASET, (uint8_t *)pZonePage);
  HAL_DSI_LongWrite(&hdsi, 0, DSI_DCS_LONG_PKT_WRITE, 2U, OTM8009A_CMD_WRTESCN,
                    pSyncLeft);
  HAL_DSI_ShortWrite(&hdsi, 0, DSI_DCS_SHORT_PKT_WRITE_P1, OTM8009A_CMD_TEEON,
                     OTM8009A_TEEON_TELOM_VBLANKING_INFO_ONLY);

  LCD_FrontFB = (uint32_t)FB0_ADDRESS;
  LCD_PendingFB = LCD_FrontFB;
  LTDC_LAYER(&hltdc, 0)->CFBAR = LCD_FrontFB;
  __HAL_LTDC_RELOAD_IMMEDIATE_CONFIG(&hltdc);
  LCD_SetUpdateRegion(0U);

  LCD_ActiveZone = LCD_ZONES;
  LCD_RefreshReq = 0U;
}

/* -------------------------------------------------------------------------- */
/* LVGL port                                                                  */
/* -------------------------------------------------------------------------- */

/* LVGL finished a frame: hand the new front buffer to the TE handler. */
static void LCD_RequestRefresh(const void *framebuffer) {
  LCD_PendingFB = (uint32_t)framebuffer;
  LCD_RefreshReq = 1U;
}

/* LVGL flush callback. In direct mode flush_cb is called once per dirty area
 * of the frame, always with px_map = start of the framebuffer. Only the last
 * call (lv_display_flush_is_last) means the frame is complete and can be
 * presented; the others are released at once. */
static void LCD_Flush(lv_display_t *disp, const lv_area_t *area,
                      uint8_t *px_map) {
  LV_UNUSED(area);

  if (lv_display_flush_is_last(disp)) // This is the last flush?
  {
	//SCB_CleanInvalidateDCache_by_Addr((uint32_t *)px_map, (int32_t)(LCD_BYTES_PER_PIXEL * LCD_PANEL_WIDTH * LCD_PANEL_HEIGHT));
    LCD_RequestRefresh(px_map);
  } else {
    lv_display_flush_ready(disp);
  }
}

/* -------------------------------------------------------------------------- */
/* Public                                                                     */
/* -------------------------------------------------------------------------- */

/* Turn the panel off with a DCS DISPOFF command (kept for power-down paths). */
void LCD_DisplayOff(DSI_HandleTypeDef *hdsi) {
  HAL_DSI_ShortWrite(hdsi, 0, DSI_DCS_SHORT_PKT_WRITE_P1, OTM8009A_CMD_DISPOFF, 0x00);
}

/* Full display bring-up. Order matters: the DSI clock is enabled by
 * HAL_DSI_Init(), and every panel command blocks on the command FIFO, so the
 * host must be initialised and started before the OTM8009A sequence. */
void LCD_Init(void) {
  LCD_Reset();
  LCD_LTDC_Init();
  LCD_DSI_Init();
  LCD_DMA2D_Init();

  LCD_DSI_SetCommandMode(1U);
  /* Start the host, wake the panel up in LP command mode, then back to HS. */
  HAL_DSI_Start(&hdsi);
  OTM8009A_Init(OTM8009A_FORMAT_RGB888, OTM8009A_ORIENTATION_LANDSCAPE);
  LCD_DSI_SetCommandMode(0U);
  LCD_ZoneInit();

  lv_init();
  lv_tick_set_cb(HAL_GetTick);

  s_disp = lv_display_create(LCD_PANEL_WIDTH, LCD_PANEL_HEIGHT);
  lv_display_set_color_format(
      s_disp, LV_COLOR_FORMAT_ARGB8888); /* Same as LTDC config. */
  lv_display_set_flush_cb(s_disp, LCD_Flush);
  lv_display_set_buffers(s_disp, (void *)FB0_ADDRESS, (void *)FB1_ADDRESS,
                         (uint32_t)LCD_BYTES_PER_PIXEL * LCD_PANEL_WIDTH *
                             LCD_PANEL_HEIGHT,
                         LV_DISPLAY_RENDER_MODE_DIRECT);
}

/* Point LTDC at one band, set the panel column window (CASET), and start
 * the transfer. Shared by the TE and end-of-refresh handlers. */
static void LCD_RefreshZone(DSI_HandleTypeDef *hdsi, uint8_t zone)
{
  __HAL_DSI_WRAPPER_DISABLE(hdsi);
  LTDC_LAYER(&hltdc, 0)->CFBAR =
      LCD_FrontFB + ((uint32_t)zone * LCD_ZONE_WIDTH * LCD_BYTES_PER_PIXEL);
  __HAL_LTDC_RELOAD_IMMEDIATE_CONFIG(&hltdc);
  __HAL_DSI_WRAPPER_ENABLE(hdsi);

  LCD_SetUpdateRegion(zone); /* CASET must precede the refresh. */
  LCD_ActiveZone = zone;     /* Band currently in flight; LCD_ZONES = idle. */
  HAL_DSI_Refresh(hdsi);
}

/* -------------------------------------------------------------------------- */
/* HAL DSI callbacks (TE / end of refresh)                                    */
/* -------------------------------------------------------------------------- */

/* TE: swap to the pending buffer and present band 0 of the new frame. */
void HAL_DSI_TearingEffectCallback(DSI_HandleTypeDef *hdsi) {
  if (LCD_RefreshReq != 0U)
  {
    LCD_FrontFB = LCD_PendingFB;
    LCD_RefreshZone(hdsi, 0U);
    LCD_RefreshReq = 0U;
  }
}

/* End of a band: push the next band, or finish the frame and release LVGL
 * once every band has been sent. */
void HAL_DSI_EndOfRefreshCallback(DSI_HandleTypeDef *hdsi) {
  if (LCD_ActiveZone >= LCD_ZONES) { /* Spurious end-of-refresh. */
    return;
  }

  LCD_ActiveZone++;
  if (LCD_ActiveZone < LCD_ZONES)
  {
    LCD_RefreshZone(hdsi, LCD_ActiveZone);
    return;
  }

  LCD_ActiveZone = LCD_ZONES; /* Idle: the next TE starts a new frame. */

  if (s_disp != NULL) {
    lv_display_flush_ready(s_disp);
  }
}

