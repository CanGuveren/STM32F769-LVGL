#include "can_table.h"

/* TX message table: ID, frame type, DLC, cyclic flag, period (ms), offset (ms). */
const canTxTable_t canTxTable[CAN_TX_MSG_NUMBER] =
{
    { .msgNumber = CAN_TX_MSG1, .msgId = 0x623UL, .msgIsExtended = 1U, .msgDlc = 8U, .msgIsCyclic = 1U, .msgCycleTime = 10U,   .msgOffset = 0U },
    { .msgNumber = CAN_TX_MSG2, .msgId = 0x619UL, .msgIsExtended = 1U, .msgDlc = 8U, .msgIsCyclic = 1U, .msgCycleTime = 100U,  .msgOffset = 1U },
    { .msgNumber = CAN_TX_MSG3, .msgId = 0x624UL, .msgIsExtended = 1U, .msgDlc = 8U, .msgIsCyclic = 1U, .msgCycleTime = 100U,  .msgOffset = 2U },
    { .msgNumber = CAN_TX_MSG4, .msgId = 0x626UL, .msgIsExtended = 1U, .msgDlc = 8U, .msgIsCyclic = 1U, .msgCycleTime = 100U,  .msgOffset = 3U },
    { .msgNumber = CAN_TX_MSG5, .msgId = 0x621UL, .msgIsExtended = 1U, .msgDlc = 8U, .msgIsCyclic = 1U, .msgCycleTime = 1000U, .msgOffset = 4U },
    { .msgNumber = CAN_TX_MSG6, .msgId = 0x659UL, .msgIsExtended = 1U, .msgDlc = 8U, .msgIsCyclic = 1U, .msgCycleTime = 100U,  .msgOffset = 0U }
};

/* RX message table: ID, frame type, timeout (ms). */
const canRxTable_t canRxTable[CAN_RX_MSG_NUMBER] =
{
    { .msgNumber = CAN_RX_MSG1, .msgId = 0x620UL, .msgIsExtended = 1U, .msgTimeout = 1000U  },
    { .msgNumber = CAN_RX_MSG2, .msgId = 0x625UL, .msgIsExtended = 1U, .msgTimeout = 1000U  },
    { .msgNumber = CAN_RX_MSG3, .msgId = 0x622UL, .msgIsExtended = 1U, .msgTimeout = 500U   },
    { .msgNumber = CAN_RX_MSG4, .msgId = 0x627UL, .msgIsExtended = 1U, .msgTimeout = 1000U  },
    { .msgNumber = CAN_RX_MSG5, .msgId = 0x651UL, .msgIsExtended = 1U, .msgTimeout = 12000U },
    { .msgNumber = CAN_RX_MSG6, .msgId = 0x628UL, .msgIsExtended = 1U, .msgTimeout = 1000U  },
    { .msgNumber = CAN_RX_MSG7, .msgId = 0x629UL, .msgIsExtended = 1U, .msgTimeout = 1000U  },
    { .msgNumber = CAN_RX_MSG_RPM,   .msgId = 0x080UL, .msgIsExtended = 0U, .msgTimeout = 100U  },
    { .msgNumber = CAN_RX_MSG_WHEEL, .msgId = 0x018UL, .msgIsExtended = 0U, .msgTimeout = 500U  },
    { .msgNumber = CAN_RX_MSG_ENV,   .msgId = 0x100UL, .msgIsExtended = 0U, .msgTimeout = 1500U },
    { .msgNumber = CAN_RX_MSG_TELLTALE, .msgId = 0x123UL, .msgIsExtended = 0U, .msgTimeout = 1000U }
};
