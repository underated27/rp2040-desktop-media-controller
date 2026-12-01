/**
 * @file encoder.c
 * @brief Implementation of Quadrature Rotary Encoder Decoder
 */

#include "encoder.h"
#include <stddef.h>

/**
 * 16-entry Quadrature Transition Table
 *
 * Index: (prev_state << 2) | curr_state
 *
 * Bit mapping:
 * Phase A is bit 1, Phase B is bit 0.
 * Standard Gray code sequence for Clockwise (CW):
 * 00 (0) -> 01 (1) -> 11 (3) -> 10 (2) -> 00 (0)
 *
 * Transition mappings:
 *   00 -> 01: +1 (CW)
 *   01 -> 11: +1 (CW)
 *   11 -> 10: +1 (CW)
 *   10 -> 00: +1 (CW)
 *
 * Counter-Clockwise (CCW):
 *   00 -> 10: -1 (CCW)
 *   10 -> 11: -1 (CCW)
 *   11 -> 01: -1 (CCW)
 *   01 -> 00: -1 (CCW)
 *
 * All identical states return 0.
 * All double/diagonal skips (00<->11, 01<->10) return 0 (rejected).
 */
static const int8_t QUADRATURE_TABLE[16] = {
    /* prev = 00 */
    [0]  =  0,   /* 00 -> 00 : No change */
    [1]  =  1,   /* 00 -> 01 : CW */
    [2]  = -1,   /* 00 -> 10 : CCW */
    [3]  =  0,   /* 00 -> 11 : Invalid double transition */

    /* prev = 01 */
    [4]  = -1,   /* 01 -> 00 : CCW */
    [5]  =  0,   /* 01 -> 01 : No change */
    [6]  =  0,   /* 01 -> 10 : Invalid double transition */
    [7]  =  1,   /* 01 -> 11 : CW */

    /* prev = 10 */
    [8]  =  1,   /* 10 -> 00 : CW */
    [9]  =  0,   /* 10 -> 01 : Invalid double transition */
    [10] =  0,   /* 10 -> 10 : No change */
    [11] = -1,   /* 10 -> 11 : CCW */

    /* prev = 11 */
    [12] =  0,   /* 11 -> 00 : Invalid double transition */
    [13] = -1,   /* 11 -> 01 : CCW */
    [14] =  1,   /* 11 -> 10 : CW */
    [15] =  0    /* 11 -> 11 : No change */
};

int8_t encoder_lookup_transition(uint8_t prev_state, uint8_t curr_state) {
    uint8_t idx = ((prev_state & 0x03) << 2) | (curr_state & 0x03);
    return QUADRATURE_TABLE[idx];
}

void encoder_init(encoder_t *enc, bool initial_pin_a, bool initial_pin_b,
                  uint8_t transitions_per_detent, bool invert_direction) {
    if (enc == NULL) {
        return;
    }
    enc->prev_state = ((initial_pin_a ? 1 : 0) << 1) | (initial_pin_b ? 1 : 0);
    enc->accumulator = 0;
    enc->transitions_per_detent = (transitions_per_detent > 0) ? transitions_per_detent : 4;
    enc->invert_direction = invert_direction;
}

int16_t encoder_update(encoder_t *enc, bool pin_a, bool pin_b) {
    if (enc == NULL) {
        return 0;
    }

    uint8_t curr_state = ((pin_a ? 1 : 0) << 1) | (pin_b ? 1 : 0);
    int8_t step = encoder_lookup_transition(enc->prev_state, curr_state);
    enc->prev_state = curr_state;

    if (step == 0) {
        return 0;
    }

    if (enc->invert_direction) {
        step = (int8_t)(-step);
    }

    /* Accumulate with signed overflow protection */
    if (step > 0) {
        if (enc->accumulator <= (int16_t)(32767 - step)) {
            enc->accumulator += step;
        }
    } else {
        if (enc->accumulator >= (int16_t)(-32768 - step)) {
            enc->accumulator += step;
        }
    }

    /* Check whether detent threshold has been satisfied */
    int16_t detents = 0;
    int16_t threshold = (int16_t)enc->transitions_per_detent;

    if (enc->accumulator >= threshold) {
        detents = enc->accumulator / threshold;
        enc->accumulator = enc->accumulator % threshold;
    } else if (enc->accumulator <= -threshold) {
        detents = enc->accumulator / threshold;
        enc->accumulator = enc->accumulator % threshold;
    }

    return detents;
}

void encoder_reset(encoder_t *enc, bool pin_a, bool pin_b) {
    if (enc == NULL) {
        return;
    }
    enc->prev_state = ((pin_a ? 1 : 0) << 1) | (pin_b ? 1 : 0);
    enc->accumulator = 0;
}
