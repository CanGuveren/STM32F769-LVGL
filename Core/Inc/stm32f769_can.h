/**
  ******************************************************************************
  * @file    stm32f769_can.h
  * @brief   Minimal CAN1 skeleton for STM32F769I-DISCO (PB8 = RX, PB9 = TX).
  ******************************************************************************
  */

#ifndef STM32F769_CAN_H
#define STM32F769_CAN_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f7xx_hal.h"
#include "can_table.h"

extern CAN_HandleTypeDef hcan1;

void CAN_Init(void);
void CANTx_Task(void *argument);
void CANTx_SetData(canTxMsg_e msg, const uint8_t *data, uint8_t len);

#ifdef __cplusplus
}
#endif

#endif /* STM32F769_CAN_H */
