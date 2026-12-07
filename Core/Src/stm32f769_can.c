/**
  ******************************************************************************
  * @file    stm32f769_can.c
  * @brief   Minimal CAN1 skeleton for STM32F769I-DISCO.
  *          PB8 = CAN1_RX, PB9 = CAN1_TX (AF9); pins/clocks are set up by
  *          HAL_CAN_MspInit() in stm32f7xx_hal_msp.c.
  *
  *  500 kbit/s on APB1 (54 MHz): 54 MHz / (6 * (1 + 15 + 2) tq) = 500 kbit/s,
  *  sample point (1 + 15) / 18 = 88.9 %.
  ******************************************************************************
  */

#include "stm32f769_can.h"
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"

CAN_HandleTypeDef hcan1;

#define CAN_TASK_PERIOD_MS  1000U

void CAN_Init(void)
{
  hcan1.Instance = CAN1;
  hcan1.Init.Prescaler = 6U;
  hcan1.Init.Mode = CAN_MODE_NORMAL;
  hcan1.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan1.Init.TimeSeg1 = CAN_BS1_15TQ;
  hcan1.Init.TimeSeg2 = CAN_BS2_2TQ;
  hcan1.Init.TimeTriggeredMode = DISABLE;
  hcan1.Init.AutoBusOff = ENABLE;
  hcan1.Init.AutoWakeUp = DISABLE;
  hcan1.Init.AutoRetransmission = ENABLE;
  hcan1.Init.ReceiveFifoLocked = DISABLE;
  hcan1.Init.TransmitFifoPriority = DISABLE;
  if (HAL_CAN_Init(&hcan1) != HAL_OK)
  {
    Error_Handler();
  }

  if (HAL_CAN_Start(&hcan1) != HAL_OK)
  {
    Error_Handler();
  }
}

void CAN_Task(void *argument)
{
  (void)argument;

  for (;;)
  {
    vTaskDelay(pdMS_TO_TICKS(CAN_TASK_PERIOD_MS));
  }
}
