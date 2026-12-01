/**
 * @file hid_controller.h
 * @brief USB HID Report Dispatcher and Release State Machine
 *
 * Manages USB HID report transmissions, two-phase press/release sequences,
 * and endpoint readiness checks via TinyUSB.
 */

#ifndef HID_CONTROLLER_H_
#define HID_CONTROLLER_H_

#include <stdint.h>
#include <stdbool.h>
#include "../application/control_mapping.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Maximum number of pending HID actions in the transmission queue */
#define HID_ACTION_QUEUE_SIZE 16

/**
 * @brief Transmission phase for two-stage press/release reports
 */
typedef enum {
    HID_SENDER_IDLE = 0,
    HID_SENDER_WAIT_PRESS_READY,
    HID_SENDER_WAIT_RELEASE_READY
} hid_sender_state_t;

/**
 * @brief Initialize the HID controller subsystem
 */
void hid_controller_init(void);

/**
 * @brief Queue an action for USB HID transmission
 *
 * @param action HID action to transmit
 * @return true if queued successfully, false if queue is full
 */
bool hid_controller_queue_action(const hid_action_t *action);

/**
 * @brief Service pending HID transmissions
 *
 * Must be called periodically from the main loop context (not ISR).
 */
void hid_controller_task(void);

/**
 * @brief Reset transmission state and send neutral release reports
 *
 * Clears pending queue and ensures no modifier or consumer usage remains active.
 */
void hid_controller_reset_state(void);

/**
 * @brief Check if HID controller transmission engine is currently idle
 *
 * @return true if idle and queue is empty
 */
bool hid_controller_is_idle(void);

#ifdef __cplusplus
}
#endif

#endif /* HID_CONTROLLER_H_ */
