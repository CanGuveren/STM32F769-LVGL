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

extern CAN_HandleTypeDef hcan1;

void CAN_Init(void);
void CAN_Task(void *argument);


#ifdef __cplusplus
}
#endif

#endif /* STM32F769_CAN_H */
