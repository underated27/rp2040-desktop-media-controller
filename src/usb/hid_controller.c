/**
 * @file hid_controller.c
 * @brief Implementation of USB HID Report Dispatcher and Release State Machine
 */

#include "hid_controller.h"
#include "usb_descriptors.h"
#include "tusb.h"
#include <string.h>

/* Internal FIFO Queue for HID Actions */
static hid_action_t s_action_queue[HID_ACTION_QUEUE_SIZE];
static uint8_t s_queue_head = 0;
static uint8_t s_queue_tail = 0;
static uint8_t s_queue_count = 0;

static hid_sender_state_t s_sender_state = HID_SENDER_IDLE;
static hid_action_t s_active_action;

void hid_controller_init(void) {
    s_queue_head = 0;
    s_queue_tail = 0;
    s_queue_count = 0;
    s_sender_state = HID_SENDER_IDLE;
    memset(&s_active_action, 0, sizeof(s_active_action));
}

bool hid_controller_queue_action(const hid_action_t *action) {
    if (action == NULL || action->type == ACTION_TYPE_NONE) {
        return false;
    }

    if (s_queue_count >= HID_ACTION_QUEUE_SIZE) {
        /* Transmission queue is full */
        return false;
    }

    s_action_queue[s_queue_head] = *action;
    s_queue_head = (uint8_t)((s_queue_head + 1) % HID_ACTION_QUEUE_SIZE);
    s_queue_count++;

    return true;
}

void hid_controller_task(void) {
    /* If USB is not enumerated and mounted, pause transmission */
    if (!tud_mounted()) {
        return;
    }

    switch (s_sender_state) {
        case HID_SENDER_IDLE:
            if (s_queue_count > 0 && tud_hid_ready()) {
                /* Dequeue next action to send */
                s_active_action = s_action_queue[s_queue_tail];
                s_queue_tail = (uint8_t)((s_queue_tail + 1) % HID_ACTION_QUEUE_SIZE);
                s_queue_count--;

                if (s_active_action.type == ACTION_TYPE_CONSUMER) {
                    /* Transmit active Consumer Control usage */
                    tud_hid_report(REPORT_ID_CONSUMER_CONTROL,
                                   &s_active_action.consumer_usage,
                                   sizeof(s_active_action.consumer_usage));
                    s_sender_state = HID_SENDER_WAIT_RELEASE_READY;
                } else if (s_active_action.type == ACTION_TYPE_KEYBOARD) {
                    /* Transmit active Keyboard press report */
                    uint8_t keycode[6] = { s_active_action.keyboard_keycode, 0, 0, 0, 0, 0 };
                    tud_hid_keyboard_report(REPORT_ID_KEYBOARD,
                                            s_active_action.keyboard_modifier,
                                            keycode);
                    s_sender_state = HID_SENDER_WAIT_RELEASE_READY;
                }
            }
            break;

        case HID_SENDER_WAIT_RELEASE_READY:
            if (tud_hid_ready()) {
                /* Transmit neutral release report to prevent stuck keys or repeating triggers */
                if (s_active_action.type == ACTION_TYPE_CONSUMER) {
                    uint16_t zero_usage = 0;
                    tud_hid_report(REPORT_ID_CONSUMER_CONTROL, &zero_usage, sizeof(zero_usage));
                } else if (s_active_action.type == ACTION_TYPE_KEYBOARD) {
                    tud_hid_keyboard_report(REPORT_ID_KEYBOARD, 0, NULL);
                }

                s_sender_state = HID_SENDER_IDLE;
            }
            break;

        default:
            s_sender_state = HID_SENDER_IDLE;
            break;
    }
}

void hid_controller_reset_state(void) {
    /* Flush pending queue */
    s_queue_head = 0;
    s_queue_tail = 0;
    s_queue_count = 0;
    s_sender_state = HID_SENDER_IDLE;

    /* If USB is mounted, dispatch neutral release reports */
    if (tud_mounted() && tud_hid_ready()) {
        uint16_t zero_usage = 0;
        tud_hid_report(REPORT_ID_CONSUMER_CONTROL, &zero_usage, sizeof(zero_usage));
        tud_hid_keyboard_report(REPORT_ID_KEYBOARD, 0, NULL);
    }
}

bool hid_controller_is_idle(void) {
    return (s_sender_state == HID_SENDER_IDLE) && (s_queue_count == 0);
}

/* ========================================================================== */
/*                           TinyUSB HID Callbacks                            */
/* ========================================================================== */

/**
 * Invoked when received GET_REPORT control request
 */
uint16_t tud_hid_get_report_cb(uint8_t itf, uint8_t report_id, hid_report_type_t report_type,
                               uint8_t* buffer, uint16_t reqlen) {
    (void) itf;
    (void) report_id;
    (void) report_type;
    (void) buffer;
    (void) reqlen;
    return 0;
}

/**
 * Invoked when received SET_REPORT control request or OUT endpoint data
 */
void tud_hid_set_report_cb(uint8_t itf, uint8_t report_id, hid_report_type_t report_type,
                           uint8_t const* buffer, uint16_t bufsize) {
    (void) itf;
    (void) report_id;
    (void) report_type;
    (void) buffer;
    (void) bufsize;
}
