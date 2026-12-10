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
#include <stdbool.h>
#include <string.h>

#define CAN_TASK_PERIOD_MS  (1U)
#define CANTX_STALL_MS  50U
static volatile uint32_t s_stallCount;
static TaskHandle_t s_txTask;

CAN_HandleTypeDef hcan1;

typedef struct
{
    uint8_t    data[8];
    TickType_t nextDue;
    uint32_t   overrun;
} canTxRuntime_t;

static canTxRuntime_t s_rt[CAN_TX_MSG_NUMBER];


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

  if (HAL_CAN_ActivateNotification(&hcan1, CAN_IT_TX_MAILBOX_EMPTY) != HAL_OK)
  {
    Error_Handler();
  }
}


void CANTx_SetData(canTxMsg_e msg, const uint8_t *data, uint8_t len)
{
    if ((msg >= CAN_TX_MSG_NUMBER) || (data == NULL) || (len > 8U))
    {
        return;
    }

    taskENTER_CRITICAL();
    memcpy(s_rt[msg].data, data, len);
    taskEXIT_CRITICAL();
}

static HAL_StatusTypeDef CANTx_Send(canTxMsg_e msg)
{
	const canTxTable_t *cfg = &canTxTable[msg];
	CAN_TxHeaderTypeDef canHdr = {0};
	uint8_t buf[8] = {0};
	uint32_t mailbox;

	taskENTER_CRITICAL();
	memcpy(buf, s_rt[msg].data, cfg->msgDlc);
	taskEXIT_CRITICAL();
    if (cfg->msgIsExtended != 0U)
    {
    	canHdr.IDE   = CAN_ID_EXT;
    	canHdr.ExtId = cfg->msgId;
    }
    else
    {
    	canHdr.IDE   = CAN_ID_STD;
    	canHdr.StdId = cfg->msgId;
    }
    canHdr.RTR = CAN_RTR_DATA;
    canHdr.DLC = cfg->msgDlc;
    canHdr.TransmitGlobalTime = DISABLE;
    return HAL_CAN_AddTxMessage(&hcan1, &canHdr, buf, &mailbox);
}


static void CANTx_WakeFromISR(void)
{
    BaseType_t woken = pdFALSE;

    if (s_txTask != NULL)
    {
        vTaskNotifyGiveFromISR(s_txTask, &woken);
    }
    portYIELD_FROM_ISR(woken);
}

void CANTx_Task(void *argument)
{
  (void)argument;
  s_txTask = xTaskGetCurrentTaskHandle();
  TickType_t blockedSince = 0U;
  bool wasBlocked = false;

  TickType_t now = xTaskGetTickCount();
  for (uint32_t i = 0U; i < CAN_TX_MSG_NUMBER; i++)
  {
      s_rt[i].nextDue = now + pdMS_TO_TICKS(canTxTable[i].msgOffset);
  }


  for (;;)
  {
	  TickType_t wait = portMAX_DELAY;
      bool blocked = false;

      now = xTaskGetTickCount();

      for(uint32_t i = 0U; i < CAN_TX_MSG_NUMBER; i++)
      {
    	  const canTxTable_t *c = &canTxTable[i];
    	  canTxRuntime_t *r = &s_rt[i];

    	  if(c->msgIsCyclic == 0U)
    	  {
    		  continue;
    	  }

    	  if((int32_t)(r->nextDue - now) <= 0)
    	  {
    		  if(CANTx_Send((canTxMsg_e)i) == HAL_OK)
    		  {
                  TickType_t period = pdMS_TO_TICKS(c->msgCycleTime);

                  r->nextDue += period;
    	          if ((int32_t)(r->nextDue - now) <= 0)
    	          {
    	        	  r->nextDue = now + period;
    	              r->overrun++;
    	          }
    		  }
    		  else
    		  {
                  blocked = true;
                  continue;
    		  }
    	  }
          TickType_t left = (TickType_t)(int32_t)(r->nextDue - now);
          if (left < wait)
          {
              wait = left;
          }
      }

      if (blocked)
      {
          if (!wasBlocked)
          {
              blockedSince = now;
              wasBlocked = true;
          }

          if ((TickType_t)(now - blockedSince) >= pdMS_TO_TICKS(CANTX_STALL_MS))
          {
              HAL_CAN_AbortTxRequest(&hcan1, CAN_TX_MAILBOX0 | CAN_TX_MAILBOX1 | CAN_TX_MAILBOX2);
              s_stallCount++;
              blockedSince = now;
          }
          wait = 1U;
      }
      else
      {
          wasBlocked = false;
      }

      (void)ulTaskNotifyTake(pdTRUE, wait);
  }
}

void HAL_CAN_TxMailbox0CompleteCallback(CAN_HandleTypeDef *hcan) { (void)hcan; CANTx_WakeFromISR(); }
void HAL_CAN_TxMailbox1CompleteCallback(CAN_HandleTypeDef *hcan) { (void)hcan; CANTx_WakeFromISR(); }
void HAL_CAN_TxMailbox2CompleteCallback(CAN_HandleTypeDef *hcan) { (void)hcan; CANTx_WakeFromISR(); }
void HAL_CAN_TxMailbox0AbortCallback(CAN_HandleTypeDef *hcan)    { (void)hcan; CANTx_WakeFromISR(); }
void HAL_CAN_TxMailbox1AbortCallback(CAN_HandleTypeDef *hcan)    { (void)hcan; CANTx_WakeFromISR(); }
void HAL_CAN_TxMailbox2AbortCallback(CAN_HandleTypeDef *hcan)    { (void)hcan; CANTx_WakeFromISR(); }
