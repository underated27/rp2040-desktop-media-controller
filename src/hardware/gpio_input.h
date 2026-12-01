/**
 * @file gpio_input.h
 * @brief Hardware GPIO Initialization and Sampling Interface
 */

#ifndef GPIO_INPUT_H_
#define GPIO_INPUT_H_

#include <stdbool.h>
#include <stdint.h>
#include "../../board_config.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize GPIO pins with internal pull-ups for all switches and encoder
 */
void gpio_input_init(void);

/**
 * @brief Read the active-low raw state of a mechanical switch
 *
 * @param switch_idx Switch index (1, 2, or 3)
 * @return true if physically pressed (pin driven LOW to GND), false otherwise
 */
bool gpio_input_read_switch(uint8_t switch_idx);

/**
 * @brief Read the active-low raw state of the rotary encoder button
 *
 * @return true if physically pressed (pin driven LOW to GND), false otherwise
 */
bool gpio_input_read_encoder_btn(void);

/**
 * @brief Read the raw logical levels of encoder Phase A and Phase B
 *
 * @param phase_a Pointer to receive Phase A state (0 or 1)
 * @param phase_b Pointer to receive Phase B state (0 or 1)
 */
void gpio_input_read_encoder_phases(bool *phase_a, bool *phase_b);

#ifdef __cplusplus
}
#endif

#endif /* GPIO_INPUT_H_ */
