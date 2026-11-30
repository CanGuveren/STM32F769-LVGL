/**
  ******************************************************************************
  * @file    stm32f769_uart.c
  * @brief   USART1 configuration for STM32F769I-DISCO.
  ******************************************************************************
  */

#include "stm32f769_uart.h"
#include "main.h"   /* Error_Handler */

UART_HandleTypeDef huart1;

/*
 *  Configure USART1 as 115200 8N1, TX+RX, and start it. Pins and clocks are
 *  handled by HAL_UART_MspInit() (see stm32f769_uart.h).
 */
void UART_Init(void)
{
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
}
