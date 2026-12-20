/* can_manager.h - CAN manager public API. */

#ifndef CAN_MANAGER_H_
#define CAN_MANAGER_H_

#include "can_hal.h"
#include "can_table.h"
#include "FreeRTOS.h"   /* TickType_t */

typedef enum
{
    CAN_RX_STATUS_PENDING = 0,   /* No frame received yet. */
    CAN_RX_STATUS_OK,            /* Frames are arriving within the timeout. */
    CAN_RX_STATUS_TIMEOUT,       /* No frame received within the table timeout. */
    CAN_RX_STATUS_INVALID,       /* Invalid message index. */
} canRxStatus_e;

/* Initialize CAN hardware and create the TX task. Call before vTaskStartScheduler(). */
bool CAN_Start(void);

/* Write CAN error counters to the UART log. Task context only, after
 * UART_LogInit(); never call from an ISR. */
void CAN_WriteDiag(void);

/* Update a cyclic message payload. Only 'len' bytes change; remaining bytes
 * keep their previous values. The message is sent on its own period. */
void CAN_TxSetData(canTxMsg_e msg, const uint8_t *data, uint8_t len);

/* Queue a non-cyclic (msgIsCyclic = 0) message for one transmission.
 * Bytes after 'len' are filled with CAN_CFG_INIT_FILL_BYTE. Non-blocking;
 * call from task context. New data replaces a pending frame. */
bool CAN_TxSendOnce(canTxMsg_e msg, const uint8_t *data, uint8_t len);

/* Copy the latest received frame. 'data' must be at least 8 bytes; 'dlc' may
 * be NULL. Returns false if no frame has been received yet. */
bool CAN_RxGetData(canRxMsg_e msg, uint8_t *data, uint8_t *dlc);

/* Return the RX status. msgTimeout == 0 disables timeout checking.
 * Invalid message returns CAN_RX_STATUS_INVALID. */
canRxStatus_e CAN_RxGetStatus(canRxMsg_e msg);

/* Wait for the next received frame index from the RX queue.
 * Returns true and writes the table index to '*msg' when an item was
 * received, false on timeout (waitTicks elapsed). Task context only;
 * never call from an ISR. Use CAN_RxGetData()/CAN_RxGetStatus() to read
 * the frame payload and its timeout state. */
bool CAN_RxQueueReceive(canRxMsg_e *msg, TickType_t waitTicks);

/* Number of received frame indices dropped because the RX queue was full. */
uint32_t CAN_RxGetDropCount(void);

#endif /* CAN_MANAGER_H_ */
