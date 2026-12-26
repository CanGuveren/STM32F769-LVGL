/* can_msg_handler.h - CAN message dispatch table and vehicle state.
 *
 * CAN_MsgInit() creates the CAN process task. That task receives canRxMsg_e
 * indices from the RX queue, reads payloads with CAN_RxGetData(), dispatches
 * them with CAN_MsgDispatchRx() and periodically calls CAN_MsgDispatchTimeout()
 * when a frame times out. Handlers update vehicleState_t under a short critical
 * section; LVGL reads a consistent copy with CAN_MsgGetState().
 *
 * Invalid marker: scalar fields use "all bits one" as their invalid value.
 * Telltales are individual lamp states; their invalid/fail-safe state is on.
 */

#ifndef CAN_MSG_HANDLER_H_
#define CAN_MSG_HANDLER_H_

#include "can_table.h"
#include <stdbool.h>
#include <stdint.h>

#define VEHICLE_RPM_INVALID       (0xFFFFU)
#define VEHICLE_SPEED_VALUE_INVALID (0xFFU)
#define VEHICLE_GEAR_VALUE_INVALID  (0xFFU)
#define VEHICLE_TEMP_AIR_INVALID    (0xFFU)
#define VEHICLE_CLOCK_INVALID       (0xFFFFU)

#define TELLTALE_COUNT            (9U)   /* Telltale lamps, in CAN bit order. */

typedef struct
{
    uint16_t rpm;          /* 0..16383; 0xFFFF = invalid */
    uint8_t  speedValue;     /* km/h, B0 of 0x018; 0xFF = invalid */
    uint8_t  gearValue;      /* 0 = N, 1..6 = gears, B1 of 0x018; 0xFF = invalid */
    uint8_t  tempAirValue;   /* degC, B2 of 0x018; 0xFF = invalid */
    uint16_t clockMinutes;   /* minutes since 00:00, B3:B4 of 0x018; 0xFFFF = invalid */
    /* Telltale lamps (message 0x123): 0 = lamp off, 1 = lamp on, in CAN bit
     * order (bit 0 high beam ... bit 8 ABS). Future values can encode a color
     * or mode. Invalid state (init/timeout) sets every lamp to 1 (on). */
    uint8_t  telltales[TELLTALE_COUNT];
} vehicleState_t;

/* Reset the state to all-invalid (scalar fields 0xFF, telltale lamps on) and
 * create the CAN process task. Call once from main() before the scheduler. */
void CAN_MsgInit(void);

/* Dispatch a received frame to the handler registered for 'msg'.
 * Task context only (CAN_Process_Task). */
void CAN_MsgDispatchRx(canRxMsg_e msg, const uint8_t *data, uint8_t dlc);

/* Dispatch a timeout for 'msg'. Handlers with no registered timeout function
 * are ignored. Task context only. */
void CAN_MsgDispatchTimeout(canRxMsg_e msg);

/* Copy the current vehicle state into '*out' (critical-section copy).
 * Returns false if 'out' is NULL. Safe to call from any task (LVGL_Task). */
bool CAN_MsgGetState(vehicleState_t *out);

#endif /* CAN_MSG_HANDLER_H_ */
