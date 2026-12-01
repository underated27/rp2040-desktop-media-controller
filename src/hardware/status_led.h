/**
 * @file status_led.h
 * @brief Mode Status LED Driver
 */

#ifndef STATUS_LED_H_
#define STATUS_LED_H_

#include <stdbool.h>
#include "../../board_config.h"
#include "../application/mode_manager.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize the status LED GPIO pin as output
 */
void status_led_init(void);

/**
 * @brief Update the status LED to match the active operating mode
 *
 * - Media Mode: LED OFF
 * - Macro Mode: LED ON
 *
 * @param mode Active controller operating mode
 */
void status_led_update_mode(controller_mode_t mode);

/**
 * @brief Direct boolean control of the status LED
 *
 * @param on true to illuminate, false to extinguish
 */
void status_led_set(bool on);

#ifdef __cplusplus
}
#endif

#endif /* STATUS_LED_H_ */
