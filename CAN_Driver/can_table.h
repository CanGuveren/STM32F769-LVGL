/* can_table.h - CAN message table definitions. */

#ifndef INC_CAN_TABLE_H_
#define INC_CAN_TABLE_H_

#include <stdint.h>

/* TX message indices. */
typedef enum {
	CAN_TX_MSG1,
	CAN_TX_MSG2,
	CAN_TX_MSG3,
	CAN_TX_MSG4,
	CAN_TX_MSG5,
	CAN_TX_MSG6,
	CAN_TX_MSG_NUMBER,
} canTxMsg_e;

/* RX message indices. */
typedef enum {
	CAN_RX_MSG1,
	CAN_RX_MSG2,
	CAN_RX_MSG3,
	CAN_RX_MSG4,
	CAN_RX_MSG5,
	CAN_RX_MSG6,
	CAN_RX_MSG7,
	CAN_RX_MSG_RPM,        /* 0x080: engine RPM + throttle position */
	CAN_RX_MSG_WHEEL,      /* 0x018: rear wheel speed + gear */
	CAN_RX_MSG_ENV,        /* 0x100: coolant/air temperature + battery voltage */
	CAN_RX_MSG_TELLTALE,   /* 0x123: telltale lamp bits (B0 + B1.0) */
	CAN_RX_MSG_NUMBER,
} canRxMsg_e;

/* TX message definition. Times are in milliseconds. */
typedef struct
{
    const canTxMsg_e   msgNumber;
    const uint32_t     msgId;
    const uint8_t      msgIsExtended;
    const uint8_t      msgDlc;
    const uint8_t      msgIsCyclic;
    const uint16_t     msgCycleTime;
    const uint16_t     msgOffset;
} canTxTable_t;

/* RX message definition. Timeout is in milliseconds. */
typedef struct
{
    const canRxMsg_e   msgNumber;
    const uint32_t     msgId;
    const uint8_t      msgIsExtended;
    const uint16_t     msgTimeout;
} canRxTable_t;

extern const canTxTable_t canTxTable[CAN_TX_MSG_NUMBER];
extern const canRxTable_t canRxTable[CAN_RX_MSG_NUMBER];

#endif /* INC_CAN_TABLE_H_ */
