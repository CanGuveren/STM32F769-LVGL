/**
  ******************************************************************************
  * @file    stm32f769_uart.h
  * @brief   USART1 configuration for STM32F769I-DISCO.
  ******************************************************************************
  * Only the handle is configured here. The pins (PA9/PA10), the GPIO and USART
  * clocks and the USART1 clock source are set up by HAL_UART_MspInit(), i.e.
  * by the CubeMX code in stm32f7xx_hal_msp.c.
  ******************************************************************************
  */

#ifndef STM32F769_UART_H
#define STM32F769_UART_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f7xx_hal.h"

extern UART_HandleTypeDef huart1; /* USART1, 115200 8N1. */

void UART_Init(void); /* Configure USART1 */


#ifdef __cplusplus
}
#endif

#endif /* STM32F769_UART_H */
