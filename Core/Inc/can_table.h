/*
 * can_table.h
 *
 *  Created on: 9 Ara 2026
 *      Author: ENIX
 */

#ifndef INC_CAN_TABLE_H_
#define INC_CAN_TABLE_H_

#include <stdint.h>

typedef enum {
	CAN_TX_MSG1,
	CAN_TX_MSG2,
	CAN_TX_MSG3,
	CAN_TX_MSG4,
	CAN_TX_MSG5,
	CAN_TX_MSG6,
	CAN_TX_MSG_NUMBER,
} canTxMsg_e;

typedef struct
{
    const canTxMsg_e   msgNumber;
    const uint32_t     msgId;
    const uint8_t      msgIsExtended;
    const uint8_t      msgDlc;
    const uint8_t      msgIsCyclic;
    const uint16_t     msgCycleTime;
    const uint16_t 	   msgOffset;
} canTxTable_t;

extern const canTxTable_t canTxTable[CAN_TX_MSG_NUMBER];

#endif /* INC_CAN_TABLE_H_ */
