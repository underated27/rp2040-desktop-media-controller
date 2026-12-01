/**
 * @file control_mapping.c
 * @brief Implementation of Centralized Input-to-HID Action Mapping Table
 */

#include "control_mapping.h"

hid_action_t control_mapping_get_switch_action(controller_mode_t mode, uint8_t switch_index) {
    hid_action_t act = {
        .type = ACTION_TYPE_NONE,
        .consumer_usage = 0,
        .keyboard_modifier = HID_MODIFIER_NONE,
        .keyboard_keycode = HID_KEY_NONE
    };

    if (mode == MODE_MEDIA) {
        /* Media Mode Mappings */
        switch (switch_index) {
            case 1:
                /* Switch 1: Previous Track */
                act.type = ACTION_TYPE_CONSUMER;
                act.consumer_usage = CONSUMER_USAGE_SCAN_PREVIOUS;
                break;
            case 2:
                /* Switch 2: Next Track */
                act.type = ACTION_TYPE_CONSUMER;
                act.consumer_usage = CONSUMER_USAGE_SCAN_NEXT;
                break;
            case 3:
                /* Switch 3: Play/Pause */
                act.type = ACTION_TYPE_CONSUMER;
                act.consumer_usage = CONSUMER_USAGE_PLAY_PAUSE;
                break;
            default:
                break;
        }
    } else {
        /* Macro Mode Mappings */
        switch (switch_index) {
            case 1:
                /* Switch 1: Ctrl + C (Copy) */
                act.type = ACTION_TYPE_KEYBOARD;
                act.keyboard_modifier = HID_MODIFIER_LEFT_CTRL;
                act.keyboard_keycode = HID_KEY_C;
                break;
            case 2:
                /* Switch 2: Ctrl + V (Paste) */
                act.type = ACTION_TYPE_KEYBOARD;
                act.keyboard_modifier = HID_MODIFIER_LEFT_CTRL;
                act.keyboard_keycode = HID_KEY_V;
                break;
            case 3:
                /* Switch 3: trigger the Windows microphone-mute companion */
                act.type = ACTION_TYPE_CONSUMER;
                act.consumer_usage = CONSUMER_USAGE_MIC_MUTE_TRIGGER;
                break;
            default:
                break;
        }
    }

    return act;
}

hid_action_t control_mapping_get_encoder_rotation(controller_mode_t mode, bool clockwise) {
    hid_action_t act = {
        .type = ACTION_TYPE_NONE,
        .consumer_usage = 0,
        .keyboard_modifier = HID_MODIFIER_NONE,
        .keyboard_keycode = HID_KEY_NONE
    };

    if (mode == MODE_MEDIA) {
        act.type = ACTION_TYPE_CONSUMER;
        if (clockwise) {
            act.consumer_usage = CONSUMER_USAGE_VOLUME_INCREMENT;
        } else {
            act.consumer_usage = CONSUMER_USAGE_VOLUME_DECREMENT;
        }
    } else {
        /*
         * In Macro Mode: Encoder rotation is safely ignored by default,
         * but can be configured to custom shortcuts or navigation if desired.
         */
        act.type = ACTION_TYPE_NONE;
    }

    return act;
}

hid_action_t control_mapping_get_encoder_press(controller_mode_t mode) {
    hid_action_t act = {
        .type = ACTION_TYPE_NONE,
        .consumer_usage = 0,
        .keyboard_modifier = HID_MODIFIER_NONE,
        .keyboard_keycode = HID_KEY_NONE
    };

    if (mode == MODE_MEDIA) {
        /* Short press in Media Mode: Play / Pause */
        act.type = ACTION_TYPE_CONSUMER;
        act.consumer_usage = CONSUMER_USAGE_PLAY_PAUSE;
    } else {
        /* Short press in Macro Mode: Enter key */
        act.type = ACTION_TYPE_KEYBOARD;
        act.keyboard_modifier = HID_MODIFIER_NONE;
        act.keyboard_keycode = HID_KEY_ENTER;
    }

    return act;
}
