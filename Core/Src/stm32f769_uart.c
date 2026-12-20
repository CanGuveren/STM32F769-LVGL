/**
  ******************************************************************************
  * @file    stm32f769_uart.c
  * @brief   USART1 configuration for STM32F769I-DISCO.
  ******************************************************************************
  */

#include "stm32f769_uart.h"
#include "main.h"   /* Error_Handler */
#include "FreeRTOS.h"
#include "task.h"
#include "message_buffer.h"
#include <stdarg.h>
#include <stdio.h>

UART_HandleTypeDef huart1;
static MessageBufferHandle_t msgBufHandler = NULL;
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

static void UART_LogTask(void *argument)
{
	(void)argument;
	char line[UART_LOG_LINE_MAX];

	while(1)
	{
	  size_t len = xMessageBufferReceive(msgBufHandler, line, sizeof(line), portMAX_DELAY);

	  if (len > 0U)
	  {
		  HAL_UART_Transmit(&huart1, (uint8_t *)line, (uint16_t)len, HAL_MAX_DELAY);
	  }
	}
}

void UART_LogInit(void)
{
	msgBufHandler = xMessageBufferCreate(UART_LOG_BUFFER_BYTES);

  if (msgBufHandler != NULL)
  {
	  xTaskCreate(UART_LogTask, "log", UART_LOG_TASK_STACK, NULL, UART_LOG_TASK_PRIO, NULL);
  }
}

void UART_LogWrite(const char *fmt, ...)
{
  char line[UART_LOG_LINE_MAX];
  va_list args;
  int len;

  va_start(args, fmt);
  len = vsnprintf(line, sizeof line, fmt, args);
  va_end(args);

  if (len < 0) { return; }

  if ((size_t)len >= sizeof(line))
  {
	  len = (int)(sizeof(line) - 1);
  }

  line[len++] = '\n';

  xMessageBufferSend(msgBufHandler, line, (size_t)len, 0);
}


