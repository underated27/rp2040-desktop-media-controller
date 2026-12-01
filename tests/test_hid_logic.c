/**
 * @file test_hid_logic.c
 * @brief Unit Tests for HID Report Sequences, Release Behavior, and USB Mount Simulation
 */

#include "test_framework.h"
#include "../src/application/control_mapping.h"
#include <string.h>

/* Simulated USB packet log entry */
typedef enum {
    PKT_NONE = 0,
    PKT_CONSUMER,
    PKT_KEYBOARD
} simulated_pkt_type_t;

typedef struct {
    simulated_pkt_type_t type;
    uint8_t report_id;
    uint16_t consumer_usage;
    uint8_t keyboard_modifier;
    uint8_t keyboard_keycode;
} simulated_usb_packet_t;

#define MAX_SIMULATED_PACKETS 32
static simulated_usb_packet_t s_packet_log[MAX_SIMULATED_PACKETS];
static size_t s_packet_count = 0;
static bool s_sim_usb_mounted = true;
static bool s_sim_usb_ready = true;

static void sim_reset(void) {
    s_packet_count = 0;
    memset(s_packet_log, 0, sizeof(s_packet_log));
    s_sim_usb_mounted = true;
    s_sim_usb_ready = true;
}

static void sim_record_consumer(uint8_t report_id, uint16_t usage) {
    if (s_packet_count < MAX_SIMULATED_PACKETS) {
        s_packet_log[s_packet_count].type = PKT_CONSUMER;
        s_packet_log[s_packet_count].report_id = report_id;
        s_packet_log[s_packet_count].consumer_usage = usage;
        s_packet_count++;
    }
}

static void sim_record_keyboard(uint8_t report_id, uint8_t mod, uint8_t code) {
    if (s_packet_count < MAX_SIMULATED_PACKETS) {
        s_packet_log[s_packet_count].type = PKT_KEYBOARD;
        s_packet_log[s_packet_count].report_id = report_id;
        s_packet_log[s_packet_count].keyboard_modifier = mod;
        s_packet_log[s_packet_count].keyboard_keycode = code;
        s_packet_count++;
    }
}

/* Simulated dispatcher representing hid_controller state machine logic */
typedef enum {
    SIM_DISP_IDLE = 0,
    SIM_DISP_WAIT_RELEASE
} sim_dispatcher_phase_t;

typedef struct {
    hid_action_t pending_queue[8];
    size_t q_head;
    size_t q_tail;
    size_t q_count;
    sim_dispatcher_phase_t phase;
    hid_action_t current_act;
} sim_dispatcher_t;

static void sim_dispatcher_init(sim_dispatcher_t *d) {
    memset(d, 0, sizeof(*d));
}

static bool sim_dispatcher_queue(sim_dispatcher_t *d, const hid_action_t *a) {
    if (d->q_count >= 8) return false;
    d->pending_queue[d->q_head] = *a;
    d->q_head = (d->q_head + 1) % 8;
    d->q_count++;
    return true;
}

static void sim_dispatcher_step(sim_dispatcher_t *d) {
    if (!s_sim_usb_mounted || !s_sim_usb_ready) {
        return;
    }

    if (d->phase == SIM_DISP_IDLE) {
        if (d->q_count > 0) {
            d->current_act = d->pending_queue[d->q_tail];
            d->q_tail = (d->q_tail + 1) % 8;
            d->q_count--;

            if (d->current_act.type == ACTION_TYPE_CONSUMER) {
                sim_record_consumer(REPORT_ID_CONSUMER_CONTROL, d->current_act.consumer_usage);
                d->phase = SIM_DISP_WAIT_RELEASE;
            } else if (d->current_act.type == ACTION_TYPE_KEYBOARD) {
                sim_record_keyboard(REPORT_ID_KEYBOARD, d->current_act.keyboard_modifier, d->current_act.keyboard_keycode);
                d->phase = SIM_DISP_WAIT_RELEASE;
            }
        }
    } else if (d->phase == SIM_DISP_WAIT_RELEASE) {
        if (d->current_act.type == ACTION_TYPE_CONSUMER) {
            sim_record_consumer(REPORT_ID_CONSUMER_CONTROL, 0);
        } else if (d->current_act.type == ACTION_TYPE_KEYBOARD) {
            sim_record_keyboard(REPORT_ID_KEYBOARD, 0, 0);
        }
        d->phase = SIM_DISP_IDLE;
    }
}

bool test_hid_consumer_press_release_sequence(void) {
    sim_reset();
    sim_dispatcher_t d;
    sim_dispatcher_init(&d);

    /* Queue a Play/Pause action */
    hid_action_t act = control_mapping_get_switch_action(MODE_MEDIA, 3);
    ASSERT_TRUE(sim_dispatcher_queue(&d, &act));

    /* Step 1: Transmits active usage report */
    sim_dispatcher_step(&d);
    ASSERT_EQ(s_packet_count, 1);
    ASSERT_EQ(s_packet_log[0].type, PKT_CONSUMER);
    ASSERT_EQ(s_packet_log[0].report_id, REPORT_ID_CONSUMER_CONTROL);
    ASSERT_EQ(s_packet_log[0].consumer_usage, CONSUMER_USAGE_PLAY_PAUSE);

    /* Step 2: Transmits neutral (0) release report */
    sim_dispatcher_step(&d);
    ASSERT_EQ(s_packet_count, 2);
    ASSERT_EQ(s_packet_log[1].type, PKT_CONSUMER);
    ASSERT_EQ(s_packet_log[1].report_id, REPORT_ID_CONSUMER_CONTROL);
    ASSERT_EQ(s_packet_log[1].consumer_usage, 0);

    /* Step 3: Idle, no further packets generated */
    sim_dispatcher_step(&d);
    ASSERT_EQ(s_packet_count, 2);

    return true;
}

bool test_hid_keyboard_ctrl_c_and_ctrl_v_sequences(void) {
    sim_reset();
    sim_dispatcher_t d;
    sim_dispatcher_init(&d);

    /* Queue Ctrl+C (Switch 1 in Macro Mode) */
    hid_action_t ctrl_c = control_mapping_get_switch_action(MODE_MACRO, 1);
    ASSERT_TRUE(sim_dispatcher_queue(&d, &ctrl_c));

    /* Queue Ctrl+V (Switch 2 in Macro Mode) */
    hid_action_t ctrl_v = control_mapping_get_switch_action(MODE_MACRO, 2);
    ASSERT_TRUE(sim_dispatcher_queue(&d, &ctrl_v));

    /* Step 1: Send Ctrl+C press report */
    sim_dispatcher_step(&d);
    ASSERT_EQ(s_packet_count, 1);
    ASSERT_EQ(s_packet_log[0].type, PKT_KEYBOARD);
    ASSERT_EQ(s_packet_log[0].report_id, REPORT_ID_KEYBOARD);
    ASSERT_EQ(s_packet_log[0].keyboard_modifier, HID_MODIFIER_LEFT_CTRL);
    ASSERT_EQ(s_packet_log[0].keyboard_keycode, HID_KEY_C);

    /* Step 2: Send Ctrl+C release report (zeros) */
    sim_dispatcher_step(&d);
    ASSERT_EQ(s_packet_count, 2);
    ASSERT_EQ(s_packet_log[1].type, PKT_KEYBOARD);
    ASSERT_EQ(s_packet_log[1].keyboard_modifier, 0);
    ASSERT_EQ(s_packet_log[1].keyboard_keycode, 0);

    /* Step 3: Send Ctrl+V press report */
    sim_dispatcher_step(&d);
    ASSERT_EQ(s_packet_count, 3);
    ASSERT_EQ(s_packet_log[2].type, PKT_KEYBOARD);
    ASSERT_EQ(s_packet_log[2].keyboard_modifier, HID_MODIFIER_LEFT_CTRL);
    ASSERT_EQ(s_packet_log[2].keyboard_keycode, HID_KEY_V);

    /* Step 4: Send Ctrl+V release report (zeros) */
    sim_dispatcher_step(&d);
    ASSERT_EQ(s_packet_count, 4);
    ASSERT_EQ(s_packet_log[3].type, PKT_KEYBOARD);
    ASSERT_EQ(s_packet_log[3].keyboard_modifier, 0);
    ASSERT_EQ(s_packet_log[3].keyboard_keycode, 0);

    return true;
}

bool test_hid_events_buffered_when_usb_unmounted(void) {
    sim_reset();
    sim_dispatcher_t d;
    sim_dispatcher_init(&d);

    /* USB is unmounted */
    s_sim_usb_mounted = false;

    hid_action_t act = control_mapping_get_switch_action(MODE_MEDIA, 1);
    ASSERT_TRUE(sim_dispatcher_queue(&d, &act));

    /* Step while unmounted: no packets sent, action safely retained */
    sim_dispatcher_step(&d);
    sim_dispatcher_step(&d);
    ASSERT_EQ(s_packet_count, 0);
    ASSERT_EQ(d.q_count, 1);

    /* Now USB enumerates and mounts */
    s_sim_usb_mounted = true;

    /* Step 1: Retained action sends press report */
    sim_dispatcher_step(&d);
    ASSERT_EQ(s_packet_count, 1);
    ASSERT_EQ(s_packet_log[0].consumer_usage, CONSUMER_USAGE_SCAN_PREVIOUS);

    /* Step 2: Retained action sends release report */
    sim_dispatcher_step(&d);
    ASSERT_EQ(s_packet_count, 2);
    ASSERT_EQ(s_packet_log[1].consumer_usage, 0);

    return true;
}

bool test_hid_repeated_mount_unmount_cycling(void) {
    sim_reset();
    sim_dispatcher_t d;
    sim_dispatcher_init(&d);

    for (int cycle = 0; cycle < 3; cycle++) {
        s_sim_usb_mounted = false;
        sim_dispatcher_step(&d);
        ASSERT_EQ(s_packet_count, (size_t)(cycle * 2));

        s_sim_usb_mounted = true;
        hid_action_t act = control_mapping_get_encoder_rotation(MODE_MEDIA, true);
        sim_dispatcher_queue(&d, &act);

        sim_dispatcher_step(&d); /* press */
        sim_dispatcher_step(&d); /* release */
        ASSERT_EQ(s_packet_count, (size_t)((cycle + 1) * 2));
    }

    return true;
}
