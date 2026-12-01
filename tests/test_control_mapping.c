/**
 * @file test_control_mapping.c
 * @brief Unit Tests for Input-to-HID Action Mapping Table
 */

#include "test_framework.h"
#include "../src/application/control_mapping.h"

bool test_control_mapping_media_mode(void) {
    /* Switch 1: Previous Track */
    hid_action_t sw1 = control_mapping_get_switch_action(MODE_MEDIA, 1);
    ASSERT_EQ(sw1.type, ACTION_TYPE_CONSUMER);
    ASSERT_EQ(sw1.consumer_usage, CONSUMER_USAGE_SCAN_PREVIOUS);

    /* Switch 2: Next Track */
    hid_action_t sw2 = control_mapping_get_switch_action(MODE_MEDIA, 2);
    ASSERT_EQ(sw2.type, ACTION_TYPE_CONSUMER);
    ASSERT_EQ(sw2.consumer_usage, CONSUMER_USAGE_SCAN_NEXT);

    /* Switch 3: Play/Pause */
    hid_action_t sw3 = control_mapping_get_switch_action(MODE_MEDIA, 3);
    ASSERT_EQ(sw3.type, ACTION_TYPE_CONSUMER);
    ASSERT_EQ(sw3.consumer_usage, CONSUMER_USAGE_PLAY_PAUSE);

    /* Encoder Clockwise: Volume Increment */
    hid_action_t enc_cw = control_mapping_get_encoder_rotation(MODE_MEDIA, true);
    ASSERT_EQ(enc_cw.type, ACTION_TYPE_CONSUMER);
    ASSERT_EQ(enc_cw.consumer_usage, CONSUMER_USAGE_VOLUME_INCREMENT);

    /* Encoder Counter-Clockwise: Volume Decrement */
    hid_action_t enc_ccw = control_mapping_get_encoder_rotation(MODE_MEDIA, false);
    ASSERT_EQ(enc_ccw.type, ACTION_TYPE_CONSUMER);
    ASSERT_EQ(enc_ccw.consumer_usage, CONSUMER_USAGE_VOLUME_DECREMENT);

    /* Encoder Short Press: Play/Pause */
    hid_action_t enc_btn = control_mapping_get_encoder_press(MODE_MEDIA);
    ASSERT_EQ(enc_btn.type, ACTION_TYPE_CONSUMER);
    ASSERT_EQ(enc_btn.consumer_usage, CONSUMER_USAGE_PLAY_PAUSE);

    return true;
}

bool test_control_mapping_macro_mode(void) {
    /* Switch 1: Ctrl + C */
    hid_action_t sw1 = control_mapping_get_switch_action(MODE_MACRO, 1);
    ASSERT_EQ(sw1.type, ACTION_TYPE_KEYBOARD);
    ASSERT_EQ(sw1.keyboard_modifier, HID_MODIFIER_LEFT_CTRL);
    ASSERT_EQ(sw1.keyboard_keycode, HID_KEY_C);

    /* Switch 2: Ctrl + V */
    hid_action_t sw2 = control_mapping_get_switch_action(MODE_MACRO, 2);
    ASSERT_EQ(sw2.type, ACTION_TYPE_KEYBOARD);
    ASSERT_EQ(sw2.keyboard_modifier, HID_MODIFIER_LEFT_CTRL);
    ASSERT_EQ(sw2.keyboard_keycode, HID_KEY_V);

    /* Switch 3: Microphone Mute */
    hid_action_t sw3 = control_mapping_get_switch_action(MODE_MACRO, 3);
    ASSERT_EQ(sw3.type, ACTION_TYPE_CONSUMER);
    ASSERT_EQ(sw3.consumer_usage, CONSUMER_USAGE_MIC_MUTE_TRIGGER);

    /* Encoder Rotation in Macro Mode: Safe Ignore */
    hid_action_t enc_cw = control_mapping_get_encoder_rotation(MODE_MACRO, true);
    ASSERT_EQ(enc_cw.type, ACTION_TYPE_NONE);

    hid_action_t enc_ccw = control_mapping_get_encoder_rotation(MODE_MACRO, false);
    ASSERT_EQ(enc_ccw.type, ACTION_TYPE_NONE);

    /* Encoder Short Press: Enter */
    hid_action_t enc_btn = control_mapping_get_encoder_press(MODE_MACRO);
    ASSERT_EQ(enc_btn.type, ACTION_TYPE_KEYBOARD);
    ASSERT_EQ(enc_btn.keyboard_modifier, HID_MODIFIER_NONE);
    ASSERT_EQ(enc_btn.keyboard_keycode, HID_KEY_ENTER);

    return true;
}
