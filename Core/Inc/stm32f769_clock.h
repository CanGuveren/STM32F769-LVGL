/**
  ******************************************************************************
  * @file    stm32f769_clock.h
  * @brief   System clock configuration for STM32F769I-DISCO.
  ******************************************************************************
  * HSE (25 MHz) -> PLL: 432 MHz SYSCLK (216 MHz HCLK), P=2, Q=2, R=2.
  * APB1 = HCLK/4, APB2 = HCLK/2. Flash latency 7, over-drive enabled.
  * The LTDC/DSI pixel clock (PLLSAI 417/5/2) is set up in HAL_LTDC_MspInit().
  ******************************************************************************
  */

#ifndef STM32F769_CLOCK_H
#define STM32F769_CLOCK_H

#ifdef __cplusplus
extern "C" {
#endif

void SystemClock_Config(void); /* Configure HSE/PLL, buses and flash latency. */

#ifdef __cplusplus
}
#endif

#endif /* STM32F769_CLOCK_H */
