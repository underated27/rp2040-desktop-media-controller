/**
 * @file test_debounce.c
 * @brief Unit Tests for Software Debounce Module
 */

#include "test_framework.h"
#include "../src/input/debounce.h"

bool test_debounce_single_clean_press_and_release(void) {
    debouncer_t db;
    debouncer_init(&db, 10, false);

    ASSERT_FALSE(debouncer_is_pressed(&db));
    ASSERT_FALSE(debouncer_get_press_event(&db));
    ASSERT_FALSE(debouncer_get_release_event(&db));

    /* 9 ms of raw pressed - should not qualify yet */
    for (int i = 0; i < 9; i++) {
        debouncer_update(&db, true, 1);
        ASSERT_FALSE(debouncer_is_pressed(&db));
        ASSERT_FALSE(debouncer_get_press_event(&db));
    }

    /* 10th ms - qualification threshold reached */
    debouncer_update(&db, true, 1);
    ASSERT_TRUE(debouncer_is_pressed(&db));
    ASSERT_TRUE(debouncer_get_press_event(&db));
    /* Reading clears event */
    ASSERT_FALSE(debouncer_get_press_event(&db));

    /* Continue holding for 20 ms - no new press event */
    for (int i = 0; i < 20; i++) {
        debouncer_update(&db, true, 1);
        ASSERT_TRUE(debouncer_is_pressed(&db));
        ASSERT_FALSE(debouncer_get_press_event(&db));
    }

    /* Release starts: 9 ms released - still qualified as pressed */
    for (int i = 0; i < 9; i++) {
        debouncer_update(&db, false, 1);
        ASSERT_TRUE(debouncer_is_pressed(&db));
        ASSERT_FALSE(debouncer_get_release_event(&db));
    }

    /* 10th ms of release - transition qualifies */
    debouncer_update(&db, false, 1);
    ASSERT_FALSE(debouncer_is_pressed(&db));
    ASSERT_TRUE(debouncer_get_release_event(&db));
    ASSERT_FALSE(debouncer_get_release_event(&db));

    return true;
}

bool test_debounce_noisy_press_bounce_suppression(void) {
    debouncer_t db;
    debouncer_init(&db, 10, false);

    /* Simulate switch contact bounce: oscillates every 1-2 ms */
    debouncer_update(&db, true, 2);  /* 2ms pressed */
    debouncer_update(&db, false, 1); /* bounce to open (resets candidate) */
    debouncer_update(&db, true, 3);  /* 3ms pressed */
    debouncer_update(&db, false, 2); /* bounce to open */
    debouncer_update(&db, true, 4);  /* 4ms pressed */

    /* Must still be released because it never held 10 ms continuously */
    ASSERT_FALSE(debouncer_is_pressed(&db));
    ASSERT_FALSE(debouncer_get_press_event(&db));

    /* Now contacts settle: steady pressed state for 10 ms */
    for (int i = 0; i < 10; i++) {
        debouncer_update(&db, true, 1);
    }

    /* Now it must be qualified */
    ASSERT_TRUE(debouncer_is_pressed(&db));
    ASSERT_TRUE(debouncer_get_press_event(&db));
    ASSERT_FALSE(debouncer_get_press_event(&db));

    return true;
}

bool test_debounce_button_held_continuously(void) {
    debouncer_t db;
    debouncer_init(&db, 10, false);

    /* Qualify press */
    for (int i = 0; i < 10; i++) {
        debouncer_update(&db, true, 1);
    }
    ASSERT_TRUE(debouncer_get_press_event(&db));

    /* Hold for 3000 ms */
    for (int i = 0; i < 3000; i++) {
        debouncer_update(&db, true, 1);
        ASSERT_FALSE(debouncer_get_press_event(&db));
        ASSERT_FALSE(debouncer_get_release_event(&db));
        ASSERT_TRUE(debouncer_is_pressed(&db));
    }

    return true;
}

bool test_debounce_two_separate_presses_with_release(void) {
    debouncer_t db;
    debouncer_init(&db, 10, false);

    /* First Press */
    for (int i = 0; i < 10; i++) {
        debouncer_update(&db, true, 1);
    }
    ASSERT_TRUE(debouncer_get_press_event(&db));

    /* First Release */
    for (int i = 0; i < 10; i++) {
        debouncer_update(&db, false, 1);
    }
    ASSERT_TRUE(debouncer_get_release_event(&db));

    /* Idle gap of 50 ms */
    for (int i = 0; i < 50; i++) {
        debouncer_update(&db, false, 1);
        ASSERT_FALSE(debouncer_get_press_event(&db));
        ASSERT_FALSE(debouncer_get_release_event(&db));
    }

    /* Second Press */
    for (int i = 0; i < 10; i++) {
        debouncer_update(&db, true, 1);
    }
    ASSERT_TRUE(debouncer_get_press_event(&db));

    /* Second Release */
    for (int i = 0; i < 10; i++) {
        debouncer_update(&db, false, 1);
    }
    ASSERT_TRUE(debouncer_get_release_event(&db));

    return true;
}

bool test_debounce_timer_step_variations(void) {
    debouncer_t db;
    debouncer_init(&db, 10, false);

    /* If update is called with elapsed_ms = 5 instead of 1 */
    debouncer_update(&db, true, 5);
    ASSERT_FALSE(debouncer_is_pressed(&db));
    ASSERT_FALSE(debouncer_get_press_event(&db));

    debouncer_update(&db, true, 5);
    ASSERT_TRUE(debouncer_is_pressed(&db));
    ASSERT_TRUE(debouncer_get_press_event(&db));

    /* Release with a single large jump of 15 ms */
    debouncer_update(&db, false, 15);
    ASSERT_FALSE(debouncer_is_pressed(&db));
    ASSERT_TRUE(debouncer_get_release_event(&db));

    return true;
}
