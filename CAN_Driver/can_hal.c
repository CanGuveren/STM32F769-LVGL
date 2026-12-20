/* can_hal.c - Low-level CAN1 HAL wrapper. */

#include "can_hal.h"
#include "can_cfg.h"
#include "stm32f7xx_hal.h"
#include <string.h>

static CAN_HandleTypeDef hcan1;

static CAN_HAL_TxDone_FuncPtr txDoneCallback;
static CAN_HAL_Rx_FuncPtr rxCallback;

static volatile uint32_t s_errorCount;
static volatile uint32_t s_busOffCount;
static volatile uint32_t s_errorPassiveCount;
static volatile uint32_t s_rxOverrunCount;
static volatile uint32_t s_lastErrorCode;

void HAL_CAN_MspInit(CAN_HandleTypeDef *hcan)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if (hcan->Instance == CAN1)
  {
    __HAL_RCC_CAN1_CLK_ENABLE(); /* CAN1 clock */
    __HAL_RCC_GPIOB_CLK_ENABLE(); /* GPIOB clock */

    GPIO_InitStruct.Pin = GPIO_PIN_8 | GPIO_PIN_9; /* PB8: CAN1_RX, PB9: CAN1_TX */
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF9_CAN1;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    HAL_NVIC_SetPriority(CAN1_TX_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(CAN1_TX_IRQn);

    HAL_NVIC_SetPriority(CAN1_RX0_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(CAN1_RX0_IRQn);

    HAL_NVIC_SetPriority(CAN1_SCE_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(CAN1_SCE_IRQn);
  }
}

void HAL_CAN_MspDeInit(CAN_HandleTypeDef *hcan)
{
  if (hcan->Instance == CAN1)
  {
    __HAL_RCC_CAN1_CLK_DISABLE(); /* Disable peripheral clock */

    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_8 | GPIO_PIN_9);  /* PB8: CAN1_RX, PB9: CAN1_TX */
    HAL_NVIC_DisableIRQ(CAN1_TX_IRQn);
    HAL_NVIC_DisableIRQ(CAN1_RX0_IRQn);
    HAL_NVIC_DisableIRQ(CAN1_SCE_IRQn);
  }
}

/* Accept all frames: mask is zero, so every frame goes to FIFO0. */
static bool CAN_HAL_ConfigFilters(void)
{
  CAN_FilterTypeDef canFilter = { 0U };

  canFilter.FilterBank = 0U;
  canFilter.FilterMode = CAN_FILTERMODE_IDMASK;
  canFilter.FilterScale = CAN_FILTERSCALE_32BIT;
  canFilter.FilterIdHigh = 0U;
  canFilter.FilterIdLow = 0U;
  canFilter.FilterMaskIdHigh = 0U;
  canFilter.FilterMaskIdLow = 0U;
  canFilter.FilterFIFOAssignment = CAN_RX_FIFO0;
  canFilter.FilterActivation = ENABLE;
  canFilter.SlaveStartFilterBank = 14U;

  return (HAL_CAN_ConfigFilter(&hcan1, &canFilter) == HAL_OK);
}

bool CAN_HAL_Init(CAN_HAL_TxDone_FuncPtr txDoneCb, CAN_HAL_Rx_FuncPtr rxCb)
{
  txDoneCallback = txDoneCb;
  rxCallback = rxCb;

  /* Clear diagnostic counters. */
  s_errorCount = 0U;
  s_busOffCount = 0U;
  s_errorPassiveCount = 0U;
  s_rxOverrunCount = 0U;
  s_lastErrorCode = 0U;

  hcan1.Instance = CAN1;
  hcan1.Init.Prescaler = CAN_CFG_PRESCALER;
  hcan1.Init.Mode = CAN_MODE_NORMAL;
  hcan1.Init.SyncJumpWidth = CAN_CFG_SJW_TQ;
  hcan1.Init.TimeSeg1 = CAN_CFG_BS1_TQ;
  hcan1.Init.TimeSeg2 = CAN_CFG_BS2_TQ;
  hcan1.Init.TimeTriggeredMode = DISABLE;
  hcan1.Init.AutoBusOff = ENABLE;
  hcan1.Init.AutoWakeUp = DISABLE;
  hcan1.Init.AutoRetransmission = ENABLE;
  hcan1.Init.ReceiveFifoLocked = DISABLE;
  hcan1.Init.TransmitFifoPriority = DISABLE;

  if (HAL_CAN_Init(&hcan1) != HAL_OK) { return false; }
  if (!CAN_HAL_ConfigFilters()) { return false; }
  if (HAL_CAN_Start(&hcan1) != HAL_OK) {return false;}

  return true;
}

bool CAN_HAL_InterruptEnable(void)
{
  /* TX, RX and error interrupts. CAN_IT_ERROR is the HAL gate for error flags. */
  const uint32_t its = CAN_IT_TX_MAILBOX_EMPTY
                     | CAN_IT_RX_FIFO0_MSG_PENDING
                     | CAN_IT_RX_FIFO0_OVERRUN
                     | CAN_IT_ERROR
                     | CAN_IT_ERROR_PASSIVE
                     | CAN_IT_BUSOFF
                     | CAN_IT_LAST_ERROR_CODE;

  if (HAL_CAN_ActivateNotification(&hcan1, its) != HAL_OK)
  {
    return false;
  }
  return true;
}

/* Diagnostic counters, updated in error interrupt context. */
uint32_t CAN_HAL_GetErrorCount(void)
{
  return s_errorCount;
}

uint32_t CAN_HAL_GetBusOffCount(void)
{
  return s_busOffCount;
}

uint32_t CAN_HAL_GetErrorPassiveCount(void)
{
  return s_errorPassiveCount;
}

uint32_t CAN_HAL_GetRxOverrunCount(void)
{
  return s_rxOverrunCount;
}

uint32_t CAN_HAL_GetLastErrorCode(void)
{
  return s_lastErrorCode;
}

bool CAN_HAL_TX(canTxMsg_e msg, const uint8_t *data)
{
  if (((uint32_t)msg >= (uint32_t)CAN_TX_MSG_NUMBER) || (data == NULL))
  {
    return false;
  }

  const canTxTable_t *cfg = &canTxTable[msg];
  CAN_TxHeaderTypeDef canHdr = {0};
  uint32_t mailbox;

  if (cfg->msgIsExtended != 0U)
  {
    canHdr.IDE = CAN_ID_EXT;
    canHdr.ExtId = cfg->msgId;
  }
  else
  {
    canHdr.IDE = CAN_ID_STD;
    canHdr.StdId = cfg->msgId;
  }
  canHdr.RTR = CAN_RTR_DATA;
  canHdr.DLC = cfg->msgDlc;
  canHdr.TransmitGlobalTime = DISABLE;
  return (HAL_CAN_AddTxMessage(&hcan1, &canHdr, data, &mailbox) == HAL_OK);
}

void CAN_HAL_AbortAllTx(void)
{
  (void)HAL_CAN_AbortTxRequest(&hcan1, CAN_TX_MAILBOX0 | CAN_TX_MAILBOX1 | CAN_TX_MAILBOX2);
}

static void CAN_HAL_TxDone(void)
{
  if (txDoneCallback != NULL)
  {
    txDoneCallback();
  }
}

/* ---------------------------------------------------------------------------
 * RX and error interrupt handlers
 * ------------------------------------------------------------------------- */
void CAN1_RX0_IRQHandler(void) { HAL_CAN_IRQHandler(&hcan1); }

/* CAN error interrupts (EWG/EPV/BOF/LEC) arrive through this IRQ. */
void CAN1_SCE_IRQHandler(void) { HAL_CAN_IRQHandler(&hcan1); }

void HAL_CAN_ErrorCallback(CAN_HandleTypeDef *hcan)
{
  uint32_t err = hcan->ErrorCode;

  s_errorCount++;
  s_lastErrorCode = err;

  if ((err & HAL_CAN_ERROR_BOF) != 0U)
  {
    s_busOffCount++;
  }
  if ((err & HAL_CAN_ERROR_EPV) != 0U)
  {
    s_errorPassiveCount++;
  }
  if ((err & HAL_CAN_ERROR_RX_FOV0) != 0U)
  {
    s_rxOverrunCount++;
  }

  hcan->ErrorCode = HAL_CAN_ERROR_NONE; /* Prevent accumulation. */
}

/* Drain FIFO0 and forward every received data frame to the manager. */
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
  CAN_RxHeaderTypeDef hdr;
  uint8_t data[8U] = {0U};

  while (HAL_CAN_GetRxFifoFillLevel(hcan, CAN_RX_FIFO0) > 0U)
  {
    if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &hdr, data) != HAL_OK)
    {
      break;
    }

    if (hdr.RTR != CAN_RTR_DATA)
    {
      continue; /* Remote frames carry no data; skip them. */
    }

    if (rxCallback != NULL)
    {
      bool isExt = (hdr.IDE == CAN_ID_EXT);
      rxCallback(isExt ? hdr.ExtId : hdr.StdId, isExt, (uint8_t)hdr.DLC, data);
    }
  }
}

/* ---------------------------------------------------------------------------
 * TX interrupt handler
 * ------------------------------------------------------------------------- */
void CAN1_TX_IRQHandler(void) { HAL_CAN_IRQHandler(&hcan1); }

void HAL_CAN_TxMailbox0CompleteCallback(CAN_HandleTypeDef *hcan) { (void)hcan; CAN_HAL_TxDone(); }
void HAL_CAN_TxMailbox1CompleteCallback(CAN_HandleTypeDef *hcan) { (void)hcan; CAN_HAL_TxDone(); }
void HAL_CAN_TxMailbox2CompleteCallback(CAN_HandleTypeDef *hcan) { (void)hcan; CAN_HAL_TxDone(); }
void HAL_CAN_TxMailbox0AbortCallback(CAN_HandleTypeDef *hcan)    { (void)hcan; CAN_HAL_TxDone(); }
void HAL_CAN_TxMailbox1AbortCallback(CAN_HandleTypeDef *hcan)    { (void)hcan; CAN_HAL_TxDone(); }
void HAL_CAN_TxMailbox2AbortCallback(CAN_HandleTypeDef *hcan) 	 { (void)hcan; CAN_HAL_TxDone(); }
