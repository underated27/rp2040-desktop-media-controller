/**
 * @file board_config.h
 * @brief Central Hardware and Firmware Configuration Header
 *
 * Target: Raspberry Pi Pico / RP2040 Development Board
 * Project: Dual-Mode USB HID Desktop Media and Macro Controller
 */

#ifndef BOARD_CONFIG_H_
#define BOARD_CONFIG_H_

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================== */
/*                           GPIO Pin Assignments                             */
/* ========================================================================== */

/** Rotary Encoder Quadrature Phase A input pin */
#define PIN_ENCODER_A               2

/** Rotary Encoder Quadrature Phase B input pin */
#define PIN_ENCODER_B               3

/** Rotary Encoder integrated momentary push-button */
#define PIN_ENCODER_BTN             4

/** Mechanical Key Switch 1 (Prev Track in Media, Ctrl+C in Macro) */
#define PIN_SWITCH_1                6

/** Mechanical Key Switch 2 (Next Track in Media, Ctrl+V in Macro) */
#define PIN_SWITCH_2                7

/** Mechanical Key Switch 3 (Play/Pause in Media, Mic Mute in Macro) */
#define PIN_SWITCH_3                8

/** Status LED (RP2040 Raspberry Pi Pico onboard LED is GPIO 25) */
#define PIN_STATUS_LED              25

/* ========================================================================== */
/*                         Input Polarity & Pull-Ups                          */
/* ========================================================================== */

/**
 * All switches connect between GPIO pin and Ground (GND).
 * Internal pull-up resistors are enabled in software.
 * Active-low logic: 0 = Pressed (contact closed), 1 = Released (contact open).
 */
#define SWITCH_ACTIVE_LEVEL         0

/* ========================================================================== */
/*                        Timing and Threshold Parameters                     */
/* ========================================================================== */

/** Nominal input sampling period in milliseconds */
#define INPUT_SAMPLE_PERIOD_MS      1

/** Debounce qualification duration in milliseconds (must remain stable) */
#define DEBOUNCE_THRESHOLD_MS       10

/** Long-press hold threshold for mode toggle in milliseconds */
#define LONG_PRESS_THRESHOLD_MS     1000

/* ========================================================================== */
/*                        Rotary Encoder Configuration                        */
/* ========================================================================== */

/**
 * Quadrature transitions per physical tactile detent.
 * Standard mechanical incremental encoders (e.g. EC11) typically produce
 * 4 state transitions (full quadrature cycle) per click detent.
 * Set to 2 or 1 for encoders with fewer transitions per detent.
 */
#define ENCODER_TRANSITIONS_PER_DETENT  4

/**
 * Direction inversion:
 * 0 = Use raw encoder phase direction.
 * 1 = Reverse phase direction (needed for this KY-040 wiring so clockwise
 *     raises volume and counter-clockwise lowers it).
 */
#define ENCODER_INVERT_DIRECTION        1

/* ========================================================================== */
/*                         USB Device Identifiers                             */
/* ========================================================================== */

/** USB Vendor ID (Open-source / Local testing identifier) */
#define USB_DEV_VID                 0xCAFE

/** USB Product ID */
#define USB_DEV_PID                 0x4002

/** USB Device Release Number (BCD format: 1.00) */
#define USB_DEV_BCD                 0x0100

/** Report ID for Standard 8-byte Keyboard Reports */
#define REPORT_ID_KEYBOARD          1

/** Report ID for 16-bit Consumer Control Media Reports */
#define REPORT_ID_CONSUMER_CONTROL  2

/* ========================================================================== */
/*                     Consumer Control Usage Codes                           */
/* ========================================================================== */

/** Play / Pause Toggle (HID Usage Tables Consumer Page 0x00CD) */
#define CONSUMER_USAGE_PLAY_PAUSE           0x00CD

/** Scan Next Track (HID Usage Tables Consumer Page 0x00B5) */
#define CONSUMER_USAGE_SCAN_NEXT            0x00B5

/** Scan Previous Track (HID Usage Tables Consumer Page 0x00B6) */
#define CONSUMER_USAGE_SCAN_PREVIOUS        0x00B6

/** Volume Increment (HID Usage Tables Consumer Page 0x00E9) */
#define CONSUMER_USAGE_VOLUME_INCREMENT     0x00E9

/** Volume Decrement (HID Usage Tables Consumer Page 0x00EA) */
#define CONSUMER_USAGE_VOLUME_DECREMENT     0x00EA

/**
 * Legacy Windows companion trigger. USB HID Consumer Control 0x029F actually
 * means AC Desktop Show All Windows, not microphone mute. The Windows bridge
 * recognizes this report from this Pico and toggles the default capture device.
 */
#define CONSUMER_USAGE_MIC_MUTE_TRIGGER     0x029F

/** Fallback Master Audio Mute (HID Usage Tables Consumer Page 0x00E2) */
#define CONSUMER_USAGE_MASTER_MUTE          0x00E2

#ifdef __cplusplus
}
#endif

#endif /* BOARD_CONFIG_H_ */
