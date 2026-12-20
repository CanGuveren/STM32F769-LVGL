/* can_hal.h - Low-level CAN HAL interface. */

#ifndef CAN_HAL_H_
#define CAN_HAL_H_

#include "can_table.h"
#include <stdbool.h>

/* Called from ISR when a TX mailbox becomes free. */
typedef void (*CAN_HAL_TxDone_FuncPtr)(void);

/* Called from ISR for each received data frame: ID, extended flag, DLC, payload. */
typedef void (*CAN_HAL_Rx_FuncPtr)(uint32_t id, bool isExtended, uint8_t dlc, const uint8_t *data);

bool CAN_HAL_Init(CAN_HAL_TxDone_FuncPtr txDoneCb, CAN_HAL_Rx_FuncPtr rxCb);
bool CAN_HAL_InterruptEnable(void);
void CAN_HAL_AbortAllTx(void);
bool CAN_HAL_TX(canTxMsg_e msg, const uint8_t *data);

/* Diagnostic counters updated in error interrupts. */
uint32_t CAN_HAL_GetErrorCount(void);
uint32_t CAN_HAL_GetBusOffCount(void);
uint32_t CAN_HAL_GetErrorPassiveCount(void);
uint32_t CAN_HAL_GetRxOverrunCount(void);
uint32_t CAN_HAL_GetLastErrorCode(void);

#endif /* CAN_HAL_H_ */
