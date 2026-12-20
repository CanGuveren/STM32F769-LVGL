/* can_cfg.h - CAN driver configuration. */

#ifndef CONFIG_CAN_CFG_H_
#define CONFIG_CAN_CFG_H_

#include "stm32f7xx_hal.h"   /* GPIO, alternate function and RCC macros */

/* ---------------------------------------------------------------------------
 * FreeRTOS task
 * Highest application task: CAN TX (6) > CAN process (5) > LVGL (4) >
 * LVGL draw thread "swdraw" (3) > UART log (1). Must stay below
 * configMAX_PRIORITIES (7).
 * ------------------------------------------------------------------------- */
#define CAN_CFG_TASK_NAME          "canMgr"
#define CAN_CFG_TASK_PRIORITY      (6U)
#define CAN_CFG_TASK_STACK_WORDS   (256U)      /* words: 1 KB */

/* ---------------------------------------------------------------------------
 * TX behavior
 * ------------------------------------------------------------------------- */
/* Pending TX requests are aborted if all mailboxes stay full longer than this
 * (no ACK, bus disconnected, bus-off, etc.). */
#define CAN_CFG_STALL_MS           (50U)

/* All bytes are filled with this value until CAN_TxSetData() is called. */
#define CAN_CFG_INIT_FILL_BYTE     (0x00U)

/* ---------------------------------------------------------------------------
 * RX queue
 * Every received frame whose ID is in canRxTable is pushed (as its table
 * index) to a static FreeRTOS queue. If the queue is full the new index is
 * dropped and counted (see CAN_RxGetDropCount()).
 * ------------------------------------------------------------------------- */
#define CAN_CFG_RX_QUEUE_DEPTH     (32U)

/* ---------------------------------------------------------------------------
 * Bit timing
 * bitrate = PCLK1 / (PRESCALER * (1 + BS1_TQ + BS2_TQ))
 * 54 MHz / (6 * (1 + 15 + 2)) = 500 kbit/s, sample point 88.9%
 * ------------------------------------------------------------------------- */
//#define CAN_CFG_BITRATE_BPS        (500000UL)
#define CAN_CFG_PRESCALER          (6U)     /* 1..1024 */
#define CAN_CFG_SJW_TQ             CAN_SJW_1TQ     /* 1..4    */
#define CAN_CFG_BS1_TQ             CAN_BS1_15TQ    /* 1..16   */
#define CAN_CFG_BS2_TQ             CAN_BS2_2TQ     /* 1..8    */

#endif /* CONFIG_CAN_CFG_H_ */
