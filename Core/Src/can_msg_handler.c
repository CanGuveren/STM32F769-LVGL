/* can_msg_handler.c - per-message CAN handlers and shared vehicle state. */

#include "can_msg_handler.h"
#include "can_manager.h"
#include "FreeRTOS.h"
#include "task.h"
#include <string.h>

/* CAN process task configuration. Priority 5 is below CAN TX (6) and above LVGL (4). */
#define CAN_PROC_TASK_NAME       "canProc"
#define CAN_PROC_TASK_PRIO       (5U)
#define CAN_PROC_TASK_STACK      (384U)   /* words: 1.5 KB */
#define CAN_PROC_POLL_MS         (50U)    /* RX queue wait; also timeout check period */

typedef void (*canRxHandler_t)(const uint8_t *data, uint8_t dlc);
typedef void (*canTimeoutHandler_t)(void);

typedef struct
{
    canRxMsg_e          msg;        /* Index in canRxTable. */
    canRxHandler_t      onRx;       /* Called for every received frame. */
    canTimeoutHandler_t onTimeout;  /* Called once when the frame times out. */
} canMsgHandler_t;

/* Handler prototypes. */
static void handleRpm(const uint8_t *data, uint8_t dlc);      /* 0x080 */
static void handleSpeed(const uint8_t *data, uint8_t dlc);    /* 0x018 */
static void handleTelltale(const uint8_t *data, uint8_t dlc); /* 0x123 */

static void timeoutRpm(void);
static void timeoutSpeed(void);
static void timeoutTelltale(void);

static void CAN_Process_Task(void *argument);
static void CAN_MsgCheckTimeouts(void);

/* Message -> handler table. Keys are canRxTable indices, so the CAN ID lives
 * only in canRxTable (single source of truth). */
static const canMsgHandler_t sHandlers[] =
{
    { .msg = CAN_RX_MSG_RPM,   .onRx = handleRpm,     .onTimeout = timeoutRpm },     /* 0x080 */
    { .msg = CAN_RX_MSG_WHEEL, .onRx = handleSpeed,   .onTimeout = timeoutSpeed },   /* 0x018 */
    { .msg = CAN_RX_MSG_TELLTALE, .onRx = handleTelltale, .onTimeout = timeoutTelltale }, /* 0x123 */
};

#define HANDLER_COUNT ((uint32_t)(sizeof(sHandlers) / sizeof(sHandlers[0])))

/* Written only by CAN_Process_Task, always under taskENTER_CRITICAL(). */
static vehicleState_t sState;

void CAN_MsgInit(void)
{
    memset(&sState, 0xFF, sizeof(sState));   /* Scalar fields: all bits one = invalid. */
    for (uint32_t i = 0U; i < TELLTALE_COUNT; i++)
    {
        sState.telltales[i] = 1U;            /* Invalid until first frame: all lamps on. */
    }

    /* Create the CAN process task; it starts when the scheduler starts. */
    (void)xTaskCreate(CAN_Process_Task, CAN_PROC_TASK_NAME, CAN_PROC_TASK_STACK, NULL, CAN_PROC_TASK_PRIO, NULL);
}

void CAN_MsgDispatchRx(canRxMsg_e msg, const uint8_t *data, uint8_t dlc)
{
    if ((data == NULL) || ((uint32_t)msg >= (uint32_t)CAN_RX_MSG_NUMBER))
    {
        return;
    }

    for (uint32_t i = 0U; i < HANDLER_COUNT; i++)
    {
        if ((sHandlers[i].msg == msg) && (sHandlers[i].onRx != NULL))
        {
            sHandlers[i].onRx(data, dlc);
            return;
        }
    }
}

void CAN_MsgDispatchTimeout(canRxMsg_e msg)
{
    if ((uint32_t)msg >= (uint32_t)CAN_RX_MSG_NUMBER)
    {
        return;
    }

    for (uint32_t i = 0U; i < HANDLER_COUNT; i++)
    {
        if ((sHandlers[i].msg == msg) && (sHandlers[i].onTimeout != NULL))
        {
            sHandlers[i].onTimeout();
            return;
        }
    }
}

bool CAN_MsgGetState(vehicleState_t *out)
{
    if (out == NULL)
    {
        return false;
    }

    taskENTER_CRITICAL();
    *out = sState;
    taskEXIT_CRITICAL();

    return true;
}

/* Dispatch a timeout once when a message enters the TIMEOUT state. */
static void CAN_MsgCheckTimeouts(void)
{
    static bool wasTimedOut[CAN_RX_MSG_NUMBER];

    for (uint32_t i = 0U; i < (uint32_t)CAN_RX_MSG_NUMBER; i++)
    {
        const bool timedOut = (CAN_RxGetStatus((canRxMsg_e)i) == CAN_RX_STATUS_TIMEOUT);

        if (timedOut && !wasTimedOut[i])
        {
            CAN_MsgDispatchTimeout((canRxMsg_e)i);
        }
        wasTimedOut[i] = timedOut;
    }
}

/* CAN process task: reads received frame indices from the RX queue, decodes
 * their payloads, and periodically checks for RX timeouts. */
static void CAN_Process_Task(void *argument)
{
    (void)argument;

    TickType_t diagLast = xTaskGetTickCount();

    for (;;)
    {
        canRxMsg_e canMsg;

        /* Wait for a frame index, but wake periodically to check timeouts. */
        if (CAN_RxQueueReceive(&canMsg, pdMS_TO_TICKS(CAN_PROC_POLL_MS)) == true)
        {
            uint8_t canData[8];
            uint8_t canDlc = 0U;

            if (CAN_RxGetData(canMsg, canData, &canDlc))
            {
                CAN_MsgDispatchRx(canMsg, canData, canDlc);
            }
        }

        CAN_MsgCheckTimeouts();

        /* CAN diagnostics once per second (UART_LogWrite is non-blocking). */
        if ((xTaskGetTickCount() - diagLast) >= pdMS_TO_TICKS(1000U))
        {
            diagLast = xTaskGetTickCount();
            CAN_WriteDiag();
        }
    }
}

/* ---------------------------------------------------------------------------
 * Message handlers
 * ------------------------------------------------------------------------- */

/* 0x080: engine RPM (B5:B6, big-endian). */
static void handleRpm(const uint8_t *data, uint8_t dlc)
{
    if (dlc < 7U)
    {
        return;
    }

    const uint16_t rpm = (uint16_t)(((uint16_t)data[5] << 8) | (uint16_t)data[6]);

    taskENTER_CRITICAL();
    sState.rpm = rpm;
    taskEXIT_CRITICAL();
}

/* 0x018: speedValue (B0, km/h), gearValue (B1: 0 = N, 1..6 = gears),
 * tempAirValue (B2, degC) and clock (B3 hour 0..23, B4 minute 0..59). */
static void handleSpeed(const uint8_t *data, uint8_t dlc)
{
    if (dlc < 5U)
    {
        return;
    }

    const uint8_t hour = data[3];
    const uint8_t minute = data[4];

    taskENTER_CRITICAL();
    sState.speedValue = data[0];
    sState.gearValue = data[1];
    sState.tempAirValue = data[2];
    if ((hour < 24U) && (minute < 60U))
    {
        sState.clockMinutes = (uint16_t)(((uint16_t)hour * 60U) + (uint16_t)minute);
    }
    else
    {
        sState.clockMinutes = VEHICLE_CLOCK_INVALID;
    }
    taskEXIT_CRITICAL();
}

/* 0x123: telltale lamps. Bits 0..8 of the little-endian B0:B1 word:
 * B0.0 high beam, B0.1 position lamp, B0.2 low beam, B0.3 fog beam,
 * B0.4 hazard, B0.5 TPMS, B0.6 oil alert, B0.7 engine, B1.0 ABS.
 * Reserved bits are ignored. */
static void handleTelltale(const uint8_t *data, uint8_t dlc)
{
    if (dlc < 2U)
    {
        return;
    }

    const uint16_t bits = (uint16_t)((uint16_t)data[0] | ((uint16_t)data[1] << 8));

    taskENTER_CRITICAL();
    for (uint32_t i = 0U; i < TELLTALE_COUNT; i++)
    {
        sState.telltales[i] = (uint8_t)((bits >> i) & 1U);
    }
    taskEXIT_CRITICAL();
}

/* Timeout handlers: mark the signals carried by the message as invalid. */
static void timeoutRpm(void)
{
    taskENTER_CRITICAL();
    sState.rpm = VEHICLE_RPM_INVALID;
    taskEXIT_CRITICAL();
}

static void timeoutSpeed(void)
{
    taskENTER_CRITICAL();
    sState.speedValue = VEHICLE_SPEED_VALUE_INVALID;
    sState.gearValue = VEHICLE_GEAR_VALUE_INVALID;
    sState.tempAirValue = VEHICLE_TEMP_AIR_INVALID;
    sState.clockMinutes = VEHICLE_CLOCK_INVALID;
    taskEXIT_CRITICAL();
}

static void timeoutTelltale(void)
{
    taskENTER_CRITICAL();
    for (uint32_t i = 0U; i < TELLTALE_COUNT; i++)
    {
        sState.telltales[i] = 1U;   /* Timeout: all lamps on. */
    }
    taskEXIT_CRITICAL();
}
