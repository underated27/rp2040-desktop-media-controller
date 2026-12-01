/**
 * @file main.c
 * @brief Desktop Media Controller - Firmware Main Entry Point
 *
 * Project: Design and Implementation of a Dual-Mode USB HID
 *          Desktop Media and Macro Controller Using RP2040
 * Target:  RP2040 / Raspberry Pi Pico
 */

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

#include "pico/stdlib.h"
#include "pico/time.h"
#include "tusb.h"

#include "../board_config.h"
#include "hardware/gpio_input.h"
#include "hardware/status_led.h"
#include "input/debounce.h"
#include "input/encoder.h"
#include "application/event_queue.h"
#include "application/mode_manager.h"
#include "application/control_mapping.h"
#include "usb/hid_controller.h"

/* Static Subsystem Instances (Zero Dynamic Allocation) */
static debouncer_t s_debouncer_sw1;
static debouncer_t s_debouncer_sw2;
static debouncer_t s_debouncer_sw3;
static debouncer_t s_debouncer_enc_btn;
static encoder_t   s_encoder;
static mode_manager_t s_mode_manager;
static event_queue_t  s_event_queue;

/**
 * @brief Initialize all hardware interfaces, debouncers, and application state
 */
static void system_init(void) {
    /* Initialize standard stdio (can be used over UART if desired) */
    stdio_init_all();

    /* Initialize TinyUSB stack */
    tusb_init();

    /* Initialize GPIO inputs with pull-ups */
    gpio_input_init();

    /* Initialize Mode Status LED */
    status_led_init();
    status_led_update_mode(MODE_MEDIA);

    /* Read initial physical pin states for clean startup */
    bool init_sw1 = gpio_input_read_switch(1);
    bool init_sw2 = gpio_input_read_switch(2);
    bool init_sw3 = gpio_input_read_switch(3);
    bool init_btn = gpio_input_read_encoder_btn();

    bool init_enc_a, init_enc_b;
    gpio_input_read_encoder_phases(&init_enc_a, &init_enc_b);

    /* Initialize debouncers with configured threshold */
    debouncer_init(&s_debouncer_sw1, DEBOUNCE_THRESHOLD_MS, init_sw1);
    debouncer_init(&s_debouncer_sw2, DEBOUNCE_THRESHOLD_MS, init_sw2);
    debouncer_init(&s_debouncer_sw3, DEBOUNCE_THRESHOLD_MS, init_sw3);
    debouncer_init(&s_debouncer_enc_btn, DEBOUNCE_THRESHOLD_MS, init_btn);

    /* Initialize rotary encoder decoder */
    encoder_init(&s_encoder, init_enc_a, init_enc_b,
                 ENCODER_TRANSITIONS_PER_DETENT, ENCODER_INVERT_DIRECTION);

    /* Initialize mode state machine (starts in Media Mode) */
    mode_manager_init(&s_mode_manager, MODE_MEDIA, LONG_PRESS_THRESHOLD_MS);

    /* Initialize bounded event ring buffer */
    event_queue_init(&s_event_queue);

    /* Initialize USB HID report transmission controller */
    hid_controller_init();
}

/**
 * @brief Periodic 1 ms input sampling and qualification routine
 *
 * @param elapsed_ms Milliseconds elapsed since last tick (nominal 1 ms)
 */
static void process_input_sampling(uint32_t elapsed_ms) {
    /* 1. Sample raw inputs */
    bool raw_sw1 = gpio_input_read_switch(1);
    bool raw_sw2 = gpio_input_read_switch(2);
    bool raw_sw3 = gpio_input_read_switch(3);
    bool raw_btn = gpio_input_read_encoder_btn();

    bool raw_enc_a, raw_enc_b;
    gpio_input_read_encoder_phases(&raw_enc_a, &raw_enc_b);

    /* 2. Update debouncer state machines */
    debouncer_update(&s_debouncer_sw1, raw_sw1, elapsed_ms);
    debouncer_update(&s_debouncer_sw2, raw_sw2, elapsed_ms);
    debouncer_update(&s_debouncer_sw3, raw_sw3, elapsed_ms);
    debouncer_update(&s_debouncer_enc_btn, raw_btn, elapsed_ms);

    /* 3. Update encoder quadrature decoder */
    int16_t detents = encoder_update(&s_encoder, raw_enc_a, raw_enc_b);
    if (detents > 0) {
        for (int16_t i = 0; i < detents; i++) {
            event_t ev = { .type = EVENT_ENCODER_CW, .value = 1, .timestamp_ms = 0 };
            event_queue_push(&s_event_queue, &ev);
        }
    } else if (detents < 0) {
        for (int16_t i = 0; i < -detents; i++) {
            event_t ev = { .type = EVENT_ENCODER_CCW, .value = -1, .timestamp_ms = 0 };
            event_queue_push(&s_event_queue, &ev);
        }
    }

    /* 4. Update long-press and mode state machine using debounced button level */
    bool debounced_btn_state = debouncer_is_pressed(&s_debouncer_enc_btn);
    mode_manager_update(&s_mode_manager, debounced_btn_state, elapsed_ms);

    /* Check if a mode toggle just occurred */
    if (mode_manager_get_mode_toggled(&s_mode_manager)) {
        controller_mode_t new_mode = mode_manager_get_mode(&s_mode_manager);
        status_led_update_mode(new_mode);
        hid_controller_reset_state();

        event_t ev = { .type = EVENT_MODE_CHANGED, .value = (int16_t)new_mode, .timestamp_ms = 0 };
        event_queue_push(&s_event_queue, &ev);
    }

    /* Check if encoder short press occurred */
    if (mode_manager_get_short_press(&s_mode_manager)) {
        event_t ev = { .type = EVENT_ENCODER_SHORT_PRESS, .value = 0, .timestamp_ms = 0 };
        event_queue_push(&s_event_queue, &ev);
    }

    /* 5. Check mechanical switch press events */
    if (debouncer_get_press_event(&s_debouncer_sw1)) {
        event_t ev = { .type = EVENT_SWITCH_1_PRESS, .value = 1, .timestamp_ms = 0 };
        event_queue_push(&s_event_queue, &ev);
    }

    if (debouncer_get_press_event(&s_debouncer_sw2)) {
        event_t ev = { .type = EVENT_SWITCH_2_PRESS, .value = 2, .timestamp_ms = 0 };
        event_queue_push(&s_event_queue, &ev);
    }

    if (debouncer_get_press_event(&s_debouncer_sw3)) {
        event_t ev = { .type = EVENT_SWITCH_3_PRESS, .value = 3, .timestamp_ms = 0 };
        event_queue_push(&s_event_queue, &ev);
    }
}

/**
 * @brief Dispatch queued user events to the USB HID controller
 */
static void dispatch_application_events(void) {
    event_t ev;
    controller_mode_t current_mode = mode_manager_get_mode(&s_mode_manager);

    while (event_queue_pop(&s_event_queue, &ev)) {
        hid_action_t act = { .type = ACTION_TYPE_NONE };

        switch (ev.type) {
            case EVENT_SWITCH_1_PRESS:
                act = control_mapping_get_switch_action(current_mode, 1);
                break;

            case EVENT_SWITCH_2_PRESS:
                act = control_mapping_get_switch_action(current_mode, 2);
                break;

            case EVENT_SWITCH_3_PRESS:
                act = control_mapping_get_switch_action(current_mode, 3);
                break;

            case EVENT_ENCODER_CW:
                act = control_mapping_get_encoder_rotation(current_mode, true);
                break;

            case EVENT_ENCODER_CCW:
                act = control_mapping_get_encoder_rotation(current_mode, false);
                break;

            case EVENT_ENCODER_SHORT_PRESS:
                act = control_mapping_get_encoder_press(current_mode);
                break;

            case EVENT_MODE_CHANGED:
                /* Mode transition already signaled status LED and sanitization */
                act.type = ACTION_TYPE_NONE;
                break;

            default:
                break;
        }

        if (act.type != ACTION_TYPE_NONE) {
            hid_controller_queue_action(&act);
        }
    }
}

int main(void) {
    system_init();

    uint32_t last_tick_ms = to_ms_since_boot(get_absolute_time());

    while (true) {
        /* Service TinyUSB device tasks regularly */
        tud_task();

        /* Deterministic non-blocking input sampling */
        uint32_t now_ms = to_ms_since_boot(get_absolute_time());
        if (now_ms != last_tick_ms) {
            uint32_t elapsed_ms = now_ms - last_tick_ms;
            last_tick_ms = now_ms;

            process_input_sampling(elapsed_ms);
            dispatch_application_events();
        }

        /* Advance HID report transmission and release state machine */
        hid_controller_task();
    }

    return 0;
}
