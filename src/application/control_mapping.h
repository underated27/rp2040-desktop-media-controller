/**
 * @file control_mapping.h
 * @brief Centralized Input-to-HID Action Mapping Table
 *
 * Maps physical controls (switches, encoder rotation, encoder press)
 * to USB HID reports based on the active operating mode.
 */

#ifndef CONTROL_MAPPING_H_
#define CONTROL_MAPPING_H_

#include <stdint.h>
#include <stdbool.h>
#include "mode_manager.h"
#include "../../board_config.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Standard USB HID Keyboard Modifier Bitmasks */
#define HID_MODIFIER_NONE       0x00
#define HID_MODIFIER_LEFT_CTRL  0x01
#define HID_MODIFIER_LEFT_SHIFT 0x02
#define HID_MODIFIER_LEFT_ALT   0x04
#define HID_MODIFIER_LEFT_GUI   0x08

/* Standard USB HID Keycodes (HID Usage Tables v1.12 Section 10) */
#define HID_KEY_NONE            0x00
#define HID_KEY_C               0x06
#define HID_KEY_V               0x19
#define HID_KEY_ENTER           0x28

/**
 * @brief Dispatch action type
 */
typedef enum {
    ACTION_TYPE_NONE = 0,
    ACTION_TYPE_CONSUMER,
    ACTION_TYPE_KEYBOARD
} action_type_t;

/**
 * @brief Container describing a target USB HID report action
 */
typedef struct {
    action_type_t type;
    uint16_t consumer_usage;    /**< 16-bit Consumer Control usage code */
    uint8_t keyboard_modifier;  /**< Keyboard modifier bitmask */
    uint8_t keyboard_keycode;   /**< USB HID keyboard keycode */
} hid_action_t;

/**
 * @brief Retrieve the HID action associated with a mechanical switch press
 *
 * @param mode Active operating mode (MODE_MEDIA or MODE_MACRO)
 * @param switch_index Switch index (1, 2, or 3)
 * @return hid_action_t Formatted HID action
 */
hid_action_t control_mapping_get_switch_action(controller_mode_t mode, uint8_t switch_index);

/**
 * @brief Retrieve the HID action associated with encoder rotation
 *
 * @param mode Active operating mode (MODE_MEDIA or MODE_MACRO)
 * @param clockwise true for Clockwise, false for Counter-Clockwise
 * @return hid_action_t Formatted HID action
 */
hid_action_t control_mapping_get_encoder_rotation(controller_mode_t mode, bool clockwise);

/**
 * @brief Retrieve the HID action associated with a short press of the encoder
 *
 * @param mode Active operating mode (MODE_MEDIA or MODE_MACRO)
 * @return hid_action_t Formatted HID action
 */
hid_action_t control_mapping_get_encoder_press(controller_mode_t mode);

#ifdef __cplusplus
}
#endif

#endif /* CONTROL_MAPPING_H_ */
