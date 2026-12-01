/**
 * @file mode_manager.c
 * @brief Implementation of Dual-Mode State Machine and Long-Press Controller
 */

#include "mode_manager.h"
#include <stddef.h>

void mode_manager_init(mode_manager_t *mm, controller_mode_t initial_mode,
                       uint32_t long_press_threshold_ms) {
    if (mm == NULL) {
        return;
    }
    mm->current_mode = initial_mode;
    mm->button_phase = BTN_STATE_IDLE;
    mm->hold_duration_ms = 0;
    mm->long_press_threshold_ms = (long_press_threshold_ms > 0) ? long_press_threshold_ms : 1000;
    mm->short_press_event = false;
    mm->mode_toggled_event = false;
}

void mode_manager_update(mode_manager_t *mm, bool is_pressed, uint32_t elapsed_ms) {
    if (mm == NULL) {
        return;
    }

    switch (mm->button_phase) {
        case BTN_STATE_IDLE:
            if (is_pressed) {
                /* Button just transitioned to pressed state */
                mm->button_phase = BTN_STATE_PRESSED_WAIT_LONG;
                mm->hold_duration_ms = elapsed_ms;

                if (mm->hold_duration_ms >= mm->long_press_threshold_ms) {
                    /* If threshold is reached immediately on single large step */
                    if (mm->current_mode == MODE_MEDIA) {
                        mm->current_mode = MODE_MACRO;
                    } else {
                        mm->current_mode = MODE_MEDIA;
                    }
                    mm->mode_toggled_event = true;
                    mm->button_phase = BTN_STATE_LONG_LATCHED;
                }
            }
            break;

        case BTN_STATE_PRESSED_WAIT_LONG:
            if (is_pressed) {
                mm->hold_duration_ms += elapsed_ms;

                if (mm->hold_duration_ms >= mm->long_press_threshold_ms) {
                    /* Long-press threshold reached: Toggle mode immediately */
                    if (mm->current_mode == MODE_MEDIA) {
                        mm->current_mode = MODE_MACRO;
                    } else {
                        mm->current_mode = MODE_MEDIA;
                    }
                    mm->mode_toggled_event = true;
                    mm->button_phase = BTN_STATE_LONG_LATCHED;
                }
            } else {
                /* Button released prior to long-press threshold: emit short press */
                mm->short_press_event = true;
                mm->button_phase = BTN_STATE_IDLE;
                mm->hold_duration_ms = 0;
            }
            break;

        case BTN_STATE_LONG_LATCHED:
            if (!is_pressed) {
                /* Long press completed and now released: return to IDLE without emitting short press */
                mm->button_phase = BTN_STATE_IDLE;
                mm->hold_duration_ms = 0;
            }
            break;

        default:
            mm->button_phase = BTN_STATE_IDLE;
            break;
    }
}

controller_mode_t mode_manager_get_mode(const mode_manager_t *mm) {
    if (mm == NULL) {
        return MODE_MEDIA;
    }
    return mm->current_mode;
}

void mode_manager_set_mode(mode_manager_t *mm, controller_mode_t new_mode) {
    if (mm == NULL) {
        return;
    }
    mm->current_mode = new_mode;
    mm->button_phase = BTN_STATE_IDLE;
    mm->hold_duration_ms = 0;
}

bool mode_manager_get_short_press(mode_manager_t *mm) {
    if (mm == NULL) {
        return false;
    }
    bool event = mm->short_press_event;
    mm->short_press_event = false;
    return event;
}

bool mode_manager_get_mode_toggled(mode_manager_t *mm) {
    if (mm == NULL) {
        return false;
    }
    bool event = mm->mode_toggled_event;
    mm->mode_toggled_event = false;
    return event;
}

const char* mode_manager_get_mode_name(controller_mode_t mode) {
    switch (mode) {
        case MODE_MEDIA:
            return "Media Mode";
        case MODE_MACRO:
            return "Macro Mode";
        default:
            return "Unknown Mode";
    }
}
