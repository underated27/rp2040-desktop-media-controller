/**
 * @file encoder.h
 * @brief Quadrature Rotary Encoder Decoder with Detent Accumulation
 *
 * Implements a 16-entry lookup-table transition decoder, bounce rejection,
 * configurable transitions-per-detent threshold, and direction inversion.
 */

#ifndef ENCODER_H_
#define ENCODER_H_

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Rotary encoder instance tracking structure
 */
typedef struct {
    uint8_t prev_state;                 /**< Previous 2-bit state: (A << 1) | B */
    int16_t accumulator;                /**< Net accumulated valid transitions */
    uint8_t transitions_per_detent;     /**< Number of valid transitions per detent click (typically 4 or 2) */
    bool invert_direction;              /**< Invert CW / CCW direction */
} encoder_t;

/**
 * @brief Initialize a rotary encoder instance
 *
 * @param enc Pointer to encoder instance
 * @param initial_pin_a Initial logical state of Phase A (0 or 1)
 * @param initial_pin_b Initial logical state of Phase B (0 or 1)
 * @param transitions_per_detent Number of transitions required for a single detent (e.g. 4)
 * @param invert_direction Set true to swap clockwise and counter-clockwise direction
 */
void encoder_init(encoder_t *enc, bool initial_pin_a, bool initial_pin_b,
                  uint8_t transitions_per_detent, bool invert_direction);

/**
 * @brief Process new Phase A and Phase B pin samples
 *
 * @param enc Pointer to encoder instance
 * @param pin_a Current Phase A logical state (0 or 1)
 * @param pin_b Current Phase B logical state (0 or 1)
 * @return int16_t Signed count of completed detents (positive = CW, negative = CCW, 0 = none)
 */
int16_t encoder_update(encoder_t *enc, bool pin_a, bool pin_b);

/**
 * @brief Reset the encoder accumulator and state
 *
 * @param enc Pointer to encoder instance
 * @param pin_a Current Phase A logical state
 * @param pin_b Current Phase B logical state
 */
void encoder_reset(encoder_t *enc, bool pin_a, bool pin_b);

/**
 * @brief Direct inspection of the 16-entry quadrature transition lookup table
 *
 * Provided for host-side unit testing of lookup transitions.
 *
 * @param prev_state Previous 2-bit state [0..3]
 * @param curr_state Current 2-bit state [0..3]
 * @return int8_t Step value: +1 for valid CW, -1 for valid CCW, 0 for invalid/unchanged
 */
int8_t encoder_lookup_transition(uint8_t prev_state, uint8_t curr_state);

#ifdef __cplusplus
}
#endif

#endif /* ENCODER_H_ */
