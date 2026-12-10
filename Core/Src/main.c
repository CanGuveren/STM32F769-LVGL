#include "main.h"
#include "stm32f769_mpu.h"
#include "stm32f769_clock.h"
#include "stm32f769_uart.h"
#include "stm32f769_can.h"
#include "stm32f769_lcd.h"
#include "stm32f769i_discovery_qspi.h"
#include "lvgl.h"
#include "FreeRTOS.h"
#include "task.h"
#include "lvgl_cluster_ui.h"
#include "stm32f769i_discovery_sdram.h"

#define LVGL_TASK_PRIO 4U     /* Above LVGL's internal draw thread ("swdraw", priority 3). */
#define LVGL_TASK_STACK 2048U /* Words; 8 KB. */
#define CANTX_TASK_PRIO 5U      /* Below LVGL task (4) so the UI stays responsive. */
#define CANTX_TASK_STACK 256U   /* Words; 1 KB. */
/* Needle sweep: 0 -> 270 in 10 s, then 270 -> 0 in 10 s, repeating. */
#define NEEDLE_SWEEP_MS  10000U
#define NEEDLE_ANGLE_MAX 270
#define NEEDLE_CYCLE_MS  (2U * NEEDLE_SWEEP_MS)

/* Function Prototypes -----------------------------------------------*/
static void LVGL_Task(void *argument);
static int32_t needle_angle_at(uint32_t elapsed_ms);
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
  lvgl_cluster_ui_init(NULL);
  lv_screen_load(cluster_create());
  lv_subject_set_int(subject_needle_angle, 270);

  /* CAN init stays after the display is up: a CAN/init failure must not
   * prevent the UI from coming alive (Error_Handler loops forever). */
  CAN_Init();

  xTaskCreate(LVGL_Task, "lvgl", LVGL_TASK_STACK, NULL, LVGL_TASK_PRIO, NULL);
  xTaskCreate(CANTx_Task, "canTx", CANTX_TASK_STACK, NULL, CANTX_TASK_PRIO, NULL);
  vTaskStartScheduler();
  while (1)
  {

  }
}

/* LVGL task: runs timers/rendering only; heavy drawing is handed to the draw thread. */
static void LVGL_Task(void *argument)
{
  LV_UNUSED(argument);

  uint32_t sweep_start = lv_tick_get();
  int32_t needle_angle = -1;

  for (;;)
  {
    int32_t angle = needle_angle_at(lv_tick_elaps(sweep_start));

    if (angle != needle_angle)
    {
      lv_subject_set_int(subject_needle_angle, angle);
      needle_angle = angle;
    }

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

static int32_t needle_angle_at(uint32_t elapsed_ms)
{
  uint32_t phase = elapsed_ms % NEEDLE_CYCLE_MS;

  if (phase < NEEDLE_SWEEP_MS)
  {
    return (int32_t)((phase * (uint32_t)NEEDLE_ANGLE_MAX) / NEEDLE_SWEEP_MS);
  }

  return NEEDLE_ANGLE_MAX - (int32_t)(((phase - NEEDLE_SWEEP_MS) * (uint32_t)NEEDLE_ANGLE_MAX) / NEEDLE_SWEEP_MS);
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
