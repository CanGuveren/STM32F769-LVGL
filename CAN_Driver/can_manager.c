/* can_manager.c - CAN TX scheduler and RX snapshot manager. */

#include "can_manager.h"
#include "can_cfg.h"
#include "can_hal.h"
#include "stm32f769_uart.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include <string.h>
#include <stdbool.h>

/* Runtime state for one TX table entry. */
typedef struct
{
    uint8_t data[8];
    TickType_t nextDue;
    volatile uint8_t pending;
    uint32_t overrun;
} canTxRuntime_t;

/* Runtime state for one RX table entry. */
typedef struct
{
    uint8_t    data[8];
    uint8_t    dlc;
    TickType_t lastRx;      /* Tick of the last received frame (for timeout). */
    bool       received;    /* True after the first frame has been received. */
} canRxRuntime_t;

static canTxRuntime_t sTxCtx[CAN_TX_MSG_NUMBER];
static canRxRuntime_t sRxCtx[CAN_RX_MSG_NUMBER];
static volatile uint32_t s_stallCount;
static TaskHandle_t s_txTask;

/* RX queue: carries only the canRxTable index of each received frame.
 * Statically allocated; storage is 64-bit aligned as required by the
 * FreeRTOS queue port. */
static StaticQueue_t s_rxQueueCtl;
static uint64_t s_rxQueueStorage[(CAN_CFG_RX_QUEUE_DEPTH * sizeof(canRxMsg_e) + 7U) / 8U];
static QueueHandle_t s_rxQueue;
static volatile uint32_t s_rxDropCount;

/* Called from ISR when a TX mailbox becomes free. */
static void CAN_MGR_TxDoneFromISR(void)
{
    BaseType_t woken = pdFALSE;

    if (s_txTask != NULL)
    {
        vTaskNotifyGiveFromISR(s_txTask, &woken);
    }
    portYIELD_FROM_ISR(woken);
}

/* Called from ISR for every received data frame. */
static void CAN_MGR_RxFromISR(uint32_t id, bool isExtended, uint8_t dlc, const uint8_t *data)
{
    for (uint32_t i = 0U; i < CAN_RX_MSG_NUMBER; i++)
    {
        if ((canRxTable[i].msgId == id) && ((canRxTable[i].msgIsExtended != 0U) == isExtended))
        {
            uint8_t n = (dlc > 8U) ? 8U : dlc;

            memcpy(sRxCtx[i].data, data, n);
            memset(&sRxCtx[i].data[n], 0, sizeof(sRxCtx[i].data) - n);
            sRxCtx[i].dlc = n;
            sRxCtx[i].lastRx = xTaskGetTickCountFromISR();
            sRxCtx[i].received = true;

            /* Wake the consumer task. The payload is already in sRxCtx,
             * so only the table index goes through the queue. */
            BaseType_t woken = pdFALSE;
            canRxMsg_e msg = (canRxMsg_e)i;

            if ((s_rxQueue == NULL) || (xQueueSendFromISR(s_rxQueue, &msg, &woken) != pdTRUE))
            {
                s_rxDropCount++;   /* Queue full (or not created yet). */
            }
            portYIELD_FROM_ISR(woken);

            return;
        }
    }
}

static bool CAN_MGR_Send(uint32_t i, bool clearPending)
{
    uint8_t snap[8];

    taskENTER_CRITICAL();
    memcpy(snap, sTxCtx[i].data, sizeof(snap));
    if (clearPending)
    {
        sTxCtx[i].pending = false;
    }
    taskEXIT_CRITICAL();

    return CAN_HAL_TX((canTxMsg_e)i, snap);
}

/* Periodic TX scheduler.
 * Scans the TX table, sends due cyclic messages and queued one-shot messages,
 * then sleeps until the next deadline or a TX-done notification from the ISR. */
void CAN_MGR_TxTask(void *argument)
{
  (void)argument;

  /* Enable CAN interrupts from task context after the scheduler is running. */
  if(!CAN_HAL_InterruptEnable())
  {
      s_txTask = NULL;
      vTaskDelete(NULL);
      return;
  }

  /* Timestamp when the current mailbox-blocked period started. */
  TickType_t blockedSince = 0U;
  bool wasBlocked = false;
  TickType_t now = xTaskGetTickCount();

  /* Initialize each message deadline from its table offset. */
  for (uint32_t i = 0U; i < CAN_TX_MSG_NUMBER; i++)
  {
      sTxCtx[i].nextDue = now + pdMS_TO_TICKS(canTxTable[i].msgOffset);
  }

  for (;;)
  {
      /* Sleep time for this pass; 'blocked' is set if a mailbox is full. */
      TickType_t wait = portMAX_DELAY;
      bool blocked = false;

      now = xTaskGetTickCount();

      /* Walk every table entry and handle one-shot or cyclic messages. */
      for(uint32_t i = 0U; i < CAN_TX_MSG_NUMBER; i++)
      {
    	  const canTxTable_t *c = &canTxTable[i];
    	  canTxRuntime_t *r = &sTxCtx[i];

          /* One-shot message: send once when CAN_TxSendOnce() marks it pending. */
          if (c->msgIsCyclic == 0U)
          {
              if (r->pending)
              {
                  /* CAN_MGR_Send() clears pending before the HAL call; restore on failure. */
                  if (!CAN_MGR_Send(i, true))
                  {
                	  taskENTER_CRITICAL();
                      r->pending = true;    /* Mailbox full: retry later. */
                      taskEXIT_CRITICAL();
                      blocked = true;
                  }
              }
              continue; /* No deadline to schedule for one-shot messages. */
          }

          /* Cyclic message: send when its deadline has passed. */
    	  if((int32_t)(r->nextDue - now) <= 0)
    	  {
    		  if(CAN_MGR_Send(i, false))
    		  {
                  TickType_t period = pdMS_TO_TICKS(c->msgCycleTime);

                  /* Advance deadline; resync and count overrun if we fell behind. */
                  r->nextDue += period;
    	          if ((int32_t)(r->nextDue - now) <= 0)
    	          {
    	        	  r->nextDue = now + period;
    	              r->overrun++;
    	          }
    		  }
    		  else
    		  {
                  /* Mailbox full: skip deadline update so this message retries soon. */
                  blocked = true;
                  continue;
    		  }
    	  }

          /* Must wake up by the earliest next deadline across all messages. */
          TickType_t left = (TickType_t)(int32_t)(r->nextDue - now);
          if (left < wait)
          {
              wait = left;
          }
      }

      /* Mailbox-full handling: remember when blocking started and abort stalled TX. */
      if (blocked)
      {
          if (!wasBlocked)
          {
              blockedSince = now;
              wasBlocked = true;
          }

          /* All mailboxes stayed full for too long: abort and restart timer. */
          if ((TickType_t)(now - blockedSince) >= pdMS_TO_TICKS(CAN_CFG_STALL_MS))
          {
        	  CAN_HAL_AbortAllTx();
              s_stallCount++;
              blockedSince = now;
          }
          wait = 1U; /* Poll again shortly while mailboxes are full. */
      }
      else
      {
          wasBlocked = false;
      }

      /* Wait for the next deadline, or wake early on a TX-done ISR notification. */
      (void)ulTaskNotifyTake(pdTRUE, wait);
  }
}

void CAN_WriteDiag(void)
{
    UART_LogWrite("CAN err=%lu boff=%lu epv=%lu rxo=%lu last=0x%08lX",
                  (unsigned long)CAN_HAL_GetErrorCount(),
                  (unsigned long)CAN_HAL_GetBusOffCount(),
                  (unsigned long)CAN_HAL_GetErrorPassiveCount(),
                  (unsigned long)CAN_HAL_GetRxOverrunCount(),
                  (unsigned long)CAN_HAL_GetLastErrorCode());
}

bool CAN_Start(void)
{
    s_rxDropCount = 0U;
    s_rxQueue = xQueueCreateStatic(CAN_CFG_RX_QUEUE_DEPTH, sizeof(canRxMsg_e), (uint8_t *)s_rxQueueStorage, &s_rxQueueCtl);
    if (s_rxQueue == NULL)
    {
        return false;
    }

	memset(sRxCtx, 0, sizeof(sRxCtx));
    for (uint32_t i = 0U; i < CAN_TX_MSG_NUMBER; i++) /* Reset TX payload to the fill byte. */
    {
        memset(sTxCtx[i].data, (int)CAN_CFG_INIT_FILL_BYTE, sizeof(sTxCtx[i].data));
        sTxCtx[i].pending = false;
    }

    if (!CAN_HAL_Init(CAN_MGR_TxDoneFromISR, CAN_MGR_RxFromISR)) return false;

    if (xTaskCreate(CAN_MGR_TxTask, CAN_CFG_TASK_NAME, CAN_CFG_TASK_STACK_WORDS, NULL, CAN_CFG_TASK_PRIORITY, &s_txTask) != pdPASS)
    {
        return false;
    }

    return true;
}

bool CAN_RxGetData(canRxMsg_e msg, uint8_t *data, uint8_t *dlc)
{
    bool received;

    if ((msg >= CAN_RX_MSG_NUMBER) || (data == NULL))
    {
        return false;
    }

    taskENTER_CRITICAL();
    received = sRxCtx[msg].received;
    if (received)
    {
        memcpy(data, sRxCtx[msg].data, sizeof(sRxCtx[msg].data));
        if (dlc != NULL)
        {
            *dlc = sRxCtx[msg].dlc;
        }
    }
    taskEXIT_CRITICAL();

    return received;
}

void CAN_TxSetData(canTxMsg_e msg, const uint8_t *data, uint8_t len)
{
    if ((msg >= CAN_TX_MSG_NUMBER) || (data == NULL) || (len > 8U))
    {
        return;
    }

    taskENTER_CRITICAL();
    memcpy(sTxCtx[msg].data, data, len);
    taskEXIT_CRITICAL();
}

bool CAN_TxSendOnce(canTxMsg_e msg, const uint8_t *data, uint8_t len)
{
    if ((s_txTask == NULL) || (msg >= CAN_TX_MSG_NUMBER) || (data == NULL) || (len > 8U) || (canTxTable[msg].msgIsCyclic != 0U))
    {
        return false;
    }

    taskENTER_CRITICAL();
    memset(sTxCtx[msg].data, (int)CAN_CFG_INIT_FILL_BYTE, sizeof(sTxCtx[msg].data));
    memcpy(sTxCtx[msg].data, data, len);
    sTxCtx[msg].pending = true;
    taskEXIT_CRITICAL();

    xTaskNotifyGive(s_txTask);    /* Wake the TX task without waiting for its deadline. */
    return true;
}

canRxStatus_e CAN_RxGetStatus(canRxMsg_e msg)
{
    bool received;
    TickType_t lastRxTick;
    TickType_t nowTick;

    if (msg >= CAN_RX_MSG_NUMBER)
    {
        return CAN_RX_STATUS_INVALID;
    }

    taskENTER_CRITICAL();
    received     = sRxCtx[msg].received;
    lastRxTick   = sRxCtx[msg].lastRx;
    nowTick      = xTaskGetTickCount();    /* Read in the critical section so lastRx cannot advance mid-check. */
    taskEXIT_CRITICAL();

    if (!received)
    {
        return CAN_RX_STATUS_PENDING;
    }

    if ((canRxTable[msg].msgTimeout != 0U) && ((TickType_t)(nowTick - lastRxTick) > pdMS_TO_TICKS(canRxTable[msg].msgTimeout)))
    {
        return CAN_RX_STATUS_TIMEOUT;
    }

    return CAN_RX_STATUS_OK;
}

bool CAN_RxQueueReceive(canRxMsg_e *msg, TickType_t waitTicks)
{
    if ((s_rxQueue == NULL) || (msg == NULL))
    {
        return false;
    }

    return (xQueueReceive(s_rxQueue, msg, waitTicks) == pdTRUE);
}

uint32_t CAN_RxGetDropCount(void)
{
    return s_rxDropCount;
}


