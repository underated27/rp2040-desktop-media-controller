/**
 * @file test_encoder.c
 * @brief Unit Tests for Rotary Encoder Quadrature Decoder
 */

#include "test_framework.h"
#include "../src/input/encoder.h"

bool test_encoder_lookup_table_all_16_entries(void) {
    /* 4 identical states -> 0 */
    ASSERT_EQ(encoder_lookup_transition(0, 0), 0);
    ASSERT_EQ(encoder_lookup_transition(1, 1), 0);
    ASSERT_EQ(encoder_lookup_transition(2, 2), 0);
    ASSERT_EQ(encoder_lookup_transition(3, 3), 0);

    /* 4 valid Clockwise transitions -> +1 */
    ASSERT_EQ(encoder_lookup_transition(0, 1), 1); /* 00 -> 01 */
    ASSERT_EQ(encoder_lookup_transition(1, 3), 1); /* 01 -> 11 */
    ASSERT_EQ(encoder_lookup_transition(3, 2), 1); /* 11 -> 10 */
    ASSERT_EQ(encoder_lookup_transition(2, 0), 1); /* 10 -> 00 */

    /* 4 valid Counter-Clockwise transitions -> -1 */
    ASSERT_EQ(encoder_lookup_transition(0, 2), -1); /* 00 -> 10 */
    ASSERT_EQ(encoder_lookup_transition(2, 3), -1); /* 10 -> 11 */
    ASSERT_EQ(encoder_lookup_transition(3, 1), -1); /* 11 -> 01 */
    ASSERT_EQ(encoder_lookup_transition(1, 0), -1); /* 01 -> 00 */

    /* 4 invalid double/diagonal skips -> 0 */
    ASSERT_EQ(encoder_lookup_transition(0, 3), 0); /* 00 -> 11 */
    ASSERT_EQ(encoder_lookup_transition(3, 0), 0); /* 11 -> 00 */
    ASSERT_EQ(encoder_lookup_transition(1, 2), 0); /* 01 -> 10 */
    ASSERT_EQ(encoder_lookup_transition(2, 1), 0); /* 10 -> 01 */

    return true;
}

bool test_encoder_complete_clockwise_rotation(void) {
    encoder_t enc;
    /* Start at 00 (A=0, B=0), 4 transitions per detent, not inverted */
    encoder_init(&enc, false, false, 4, false);

    /* Step 1: 00 -> 01 (A=0, B=1) */
    ASSERT_EQ(encoder_update(&enc, false, true), 0);

    /* Step 2: 01 -> 11 (A=1, B=1) */
    ASSERT_EQ(encoder_update(&enc, true, true), 0);

    /* Step 3: 11 -> 10 (A=1, B=0) */
    ASSERT_EQ(encoder_update(&enc, true, false), 0);

    /* Step 4: 10 -> 00 (A=0, B=0) - Completes 1 full detent! */
    ASSERT_EQ(encoder_update(&enc, false, false), 1);

    return true;
}

bool test_encoder_complete_counterclockwise_rotation(void) {
    encoder_t enc;
    /* Start at 00 (A=0, B=0), 4 transitions per detent, not inverted */
    encoder_init(&enc, false, false, 4, false);

    /* Step 1: 00 -> 10 (A=1, B=0) */
    ASSERT_EQ(encoder_update(&enc, true, false), 0);

    /* Step 2: 10 -> 11 (A=1, B=1) */
    ASSERT_EQ(encoder_update(&enc, true, true), 0);

    /* Step 3: 11 -> 01 (A=0, B=1) */
    ASSERT_EQ(encoder_update(&enc, false, true), 0);

    /* Step 4: 01 -> 00 (A=0, B=0) - Completes 1 full CCW detent! */
    ASSERT_EQ(encoder_update(&enc, false, false), -1);

    return true;
}

bool test_encoder_partial_rotation_no_detent(void) {
    encoder_t enc;
    encoder_init(&enc, false, false, 4, false);

    /* Only 2 CW steps: 00 -> 01 -> 11 */
    ASSERT_EQ(encoder_update(&enc, false, true), 0);
    ASSERT_EQ(encoder_update(&enc, true, true), 0);

    /* Same state repeats: no movement */
    ASSERT_EQ(encoder_update(&enc, true, true), 0);
    ASSERT_EQ(encoder_update(&enc, true, true), 0);

    return true;
}

bool test_encoder_bounce_and_invalid_transitions(void) {
    encoder_t enc;
    encoder_init(&enc, false, false, 4, false);

    /* Jitter: 00 -> 01 -> 00 -> 01 -> 00 */
    ASSERT_EQ(encoder_update(&enc, false, true), 0);  /* +1 */
    ASSERT_EQ(encoder_update(&enc, false, false), 0); /* -1 (net 0) */
    ASSERT_EQ(encoder_update(&enc, false, true), 0);  /* +1 */
    ASSERT_EQ(encoder_update(&enc, false, false), 0); /* -1 (net 0) */

    /* Illegal double leap: 00 -> 11 */
    ASSERT_EQ(encoder_update(&enc, true, true), 0);   /* rejected */

    /* Now perform clean full CW cycle from current 11:
       11 -> 10 -> 00 -> 01 -> 11 */
    ASSERT_EQ(encoder_update(&enc, true, false), 0);
    ASSERT_EQ(encoder_update(&enc, false, false), 0);
    ASSERT_EQ(encoder_update(&enc, false, true), 0);
    ASSERT_EQ(encoder_update(&enc, true, true), 1);   /* Exactly 1 detent */

    return true;
}

bool test_encoder_multiple_consecutive_detents(void) {
    encoder_t enc;
    encoder_init(&enc, false, false, 4, false);

    int total_detents = 0;
    /* Run 3 full CW cycles (12 transitions) */
    for (int cycle = 0; cycle < 3; cycle++) {
        total_detents += encoder_update(&enc, false, true);
        total_detents += encoder_update(&enc, true, true);
        total_detents += encoder_update(&enc, true, false);
        total_detents += encoder_update(&enc, false, false);
    }

    ASSERT_EQ(total_detents, 3);
    return true;
}

bool test_encoder_direction_inversion(void) {
    encoder_t enc;
    /* Invert direction = true */
    encoder_init(&enc, false, false, 4, true);

    /* Perform CW sequence: should produce -1 (CCW output) */
    ASSERT_EQ(encoder_update(&enc, false, true), 0);
    ASSERT_EQ(encoder_update(&enc, true, true), 0);
    ASSERT_EQ(encoder_update(&enc, true, false), 0);
    ASSERT_EQ(encoder_update(&enc, false, false), -1);

    return true;
}
