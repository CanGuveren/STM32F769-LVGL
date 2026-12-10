#include "can_table.h"

const canTxTable_t canTxTable[CAN_TX_MSG_NUMBER] =
{
    {
        .msgNumber     = CAN_TX_MSG1,
        .msgId         = 0x623UL,
        .msgIsExtended = 1U,
        .msgDlc        = 8U,
        .msgIsCyclic   = 1U,
        .msgCycleTime  = 10U,
		.msgOffset = 0U,
    },
    {
        .msgNumber     = CAN_TX_MSG2,
        .msgId         = 0x619UL,
        .msgIsExtended = 1U,
        .msgDlc        = 8U,
        .msgIsCyclic   = 1U,
        .msgCycleTime  = 100U,
		.msgOffset = 1U,
    },
    {
        .msgNumber     = CAN_TX_MSG3,
        .msgId         = 0x624UL,
        .msgIsExtended = 1U,
        .msgDlc        = 8U,
        .msgIsCyclic   = 1U,
        .msgCycleTime  = 100U,
		.msgOffset = 2U,
    },
    {
        .msgNumber     = CAN_TX_MSG4,
        .msgId         = 0x626UL,
        .msgIsExtended = 1U,
        .msgDlc        = 8U,
        .msgIsCyclic   = 1U,
        .msgCycleTime  = 100U,
		.msgOffset = 3U,
    },
    {
        .msgNumber     = CAN_TX_MSG5,
        .msgId         = 0x621UL,
        .msgIsExtended = 1U,
        .msgDlc        = 8U,
        .msgIsCyclic   = 1U,
        .msgCycleTime  = 1000U,
		.msgOffset = 4U,
    },
    {
        .msgNumber     = CAN_TX_MSG6,
        .msgId         = 0x659UL,
        .msgIsExtended = 1U,
        .msgDlc        = 8U,
        .msgIsCyclic   = 1U,
        .msgCycleTime  = 100U,
		.msgOffset = 0U,
    }
};
