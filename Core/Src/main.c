#include "main.h"
#include "stm32f769_mpu.h"
#include "stm32f769_clock.h"
#include "stm32f769_uart.h"
#include "stm32f769_lcd.h"
#include "stm32f769i_discovery_qspi.h"
#include "lvgl.h"
#include "FreeRTOS.h"
#include "task.h"
#include "lvgl_motorcycle_project.h"
#include "cluster_ui.h"
#include "stm32f769i_discovery_sdram.h"
#include "can_manager.h"
#include "can_msg_handler.h"

/* Task priorities (higher number = higher priority):
 * CAN TX (6, can_cfg.h) > CAN process (5) > LVGL (4) > "swdraw" (3) > log (1). */
#define LVGL_TASK_PRIO 4U     /* Above LVGL's internal draw thread ("swdraw", priority 3). */
#define LVGL_TASK_STACK 2048U /* Words; 8 KB. */

/* Function Prototypes -----------------------------------------------*/
static void LVGL_Task(void *argument);
/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* MPU Configuration--------------------------------------------------------*/
  MPU_Config();
  HAL_Init(); // Reset of all peripherals, Initializes the Flash interface and the Systick.
  SystemClock_Config(); // Configure the system clock

  SCB->CCR |= SCB_CCR_BP_Msk;
  __DSB();
  SCB_EnableICache();
  SCB_EnableDCache();

  /* Initialize all configured peripherals */
  UART_Init();
  BSP_QSPI_Init();
  BSP_QSPI_EnableMemoryMappedMode();
  BSP_SDRAM_Init();
  LCD_Init();

  /* LVGL Pro Editor export. */
  lvgl_motorcycle_project_init(NULL);
  lv_obj_t *screen = speedometer_create();
  lv_screen_load(screen);
  ClusterUI_Init(screen);

  /* CAN init stays after the display is up: a CAN/init failure must not
   * prevent the UI from coming alive (Error_Handler loops forever).
   * UART_LogInit() comes first so CAN failures can be logged. */
  UART_LogInit();
  CAN_MsgInit();   /* Creates CAN_Process_Task; all vehicle signals start invalid (0xFF). */
  CAN_Start();

  xTaskCreate(LVGL_Task, "lvgl", LVGL_TASK_STACK, NULL, LVGL_TASK_PRIO, NULL);
  UART_LogWrite("Start");

  vTaskStartScheduler();
  while (1)
  {

  }
}

/* LVGL task: runs timers/rendering only; heavy drawing is handed to the draw thread. */
static void LVGL_Task(void *argument)
{
  LV_UNUSED(argument);

  for (;;)
  {
    ClusterUI_Update();

    uint32_t wait_ms = lv_timer_handler();

    if (wait_ms == LV_NO_TIMER_READY)
    {
      wait_ms = LV_DEF_REFR_PERIOD;
    }
    else if (wait_ms < 1U)
    {
      wait_ms = 1U;
    }

    lv_sleep_ms(wait_ms);
  }
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
    __NOP();
  }
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{

}
#endif /* USE_FULL_ASSERT */
