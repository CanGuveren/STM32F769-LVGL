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
static void handleRpmThrottle(const uint8_t *data, uint8_t dlc);  /* 0x080 */
static void handleSpeedGear(const uint8_t *data, uint8_t dlc);    /* 0x018 */
static void handleEnvironment(const uint8_t *data, uint8_t dlc);   /* 0x100 */
static void handleTelltale(const uint8_t *data, uint8_t dlc);      /* 0x123 */

static void timeoutRpmThrottle(void);
static void timeoutSpeedGear(void);
static void timeoutEnvironment(void);
static void timeoutTelltale(void);

static void CAN_Process_Task(void *argument);
static void CAN_MsgCheckTimeouts(void);

/* Message -> handler table. Keys are canRxTable indices, so the CAN ID lives
 * only in canRxTable (single source of truth). */
static const canMsgHandler_t sHandlers[] =
{
    { .msg = CAN_RX_MSG_RPM,   .onRx = handleRpmThrottle,  .onTimeout = timeoutRpmThrottle },   /* 0x080 */
    { .msg = CAN_RX_MSG_WHEEL, .onRx = handleSpeedGear,    .onTimeout = timeoutSpeedGear },     /* 0x018 */
    { .msg = CAN_RX_MSG_ENV,   .onRx = handleEnvironment,  .onTimeout = timeoutEnvironment },   /* 0x100 */
    { .msg = CAN_RX_MSG_TELLTALE, .onRx = handleTelltale,  .onTimeout = timeoutTelltale },     /* 0x123 */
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

/* 0x080: engine RPM (B5:B6, big-endian) and throttle position (B4 / 2 = %). */
static void handleRpmThrottle(const uint8_t *data, uint8_t dlc)
{
    if (dlc < 7U)
    {
        return;
    }

    const uint16_t rpm = (uint16_t)(((uint16_t)data[5] << 8) | (uint16_t)data[6]);
    const uint8_t throttle = (uint8_t)(data[4] / 2U);

    taskENTER_CRITICAL();
    sState.rpm = rpm;
    sState.throttle_pct = throttle;
    taskEXIT_CRITICAL();
}

/* 0x018: gear (B4 bits 7..5) and rear wheel speed in km/h
 * (B4 bits 4..0 as high part, B5 bits 7..4 as low part). */
static void handleSpeedGear(const uint8_t *data, uint8_t dlc)
{
    if (dlc < 6U)
    {
        return;
    }

    const uint8_t rawGear = (uint8_t)(data[4] >> 5);
    const int8_t gear = (rawGear <= 6U) ? (int8_t)rawGear : VEHICLE_GEAR_INVALID;
    const uint16_t speed = (uint16_t)(((uint16_t)(data[4] & 0x1FU) << 4) | (uint16_t)(data[5] >> 4));

    taskENTER_CRITICAL();
    sState.speed_kmh = speed;
    sState.gear = gear;
    taskEXIT_CRITICAL();
}

/* 0x100: coolant temperature raw (B3), battery deci-volt (B4),
 * air temperature raw (B5). Temperatures are shown as raw - 40. */
static void handleEnvironment(const uint8_t *data, uint8_t dlc)
{
    if (dlc < 6U)
    {
        return;
    }

    taskENTER_CRITICAL();
    sState.coolant_raw = data[3];
    sState.battery_dv = data[4];
    sState.air_raw = data[5];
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
static void timeoutRpmThrottle(void)
{
    taskENTER_CRITICAL();
    sState.rpm = VEHICLE_RPM_INVALID;
    sState.throttle_pct = VEHICLE_THROTTLE_INVALID;
    taskEXIT_CRITICAL();
}

static void timeoutSpeedGear(void)
{
    taskENTER_CRITICAL();
    sState.speed_kmh = VEHICLE_SPEED_INVALID;
    sState.gear = VEHICLE_GEAR_INVALID;
    taskEXIT_CRITICAL();
}

static void timeoutEnvironment(void)
{
    taskENTER_CRITICAL();
    sState.coolant_raw = VEHICLE_TEMP_RAW_INVALID;
    sState.battery_dv = VEHICLE_BATTERY_INVALID;
    sState.air_raw = VEHICLE_TEMP_RAW_INVALID;
    taskEXIT_CRITICAL();
}

static void timeoutTelltale(void)
{
    taskENTER_CRITICAL();
    for (uint32_t i = 0U; i < TELLTALE_COUNT; i++)
    {
        sState.telltales[i] = 1U;   /* Timeout: fail-safe, all lamps on. */
    }
    taskEXIT_CRITICAL();
}
