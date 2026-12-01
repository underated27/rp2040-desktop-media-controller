/**
 * @file test_mode_manager.c
 * @brief Unit Tests for Long-Press and Dual-Mode State Machine
 */

#include "test_framework.h"
#include "../src/application/mode_manager.h"

bool test_mode_manager_short_press_below_threshold(void) {
    mode_manager_t mm;
    mode_manager_init(&mm, MODE_MEDIA, 1000);

    ASSERT_EQ(mode_manager_get_mode(&mm), MODE_MEDIA);
    ASSERT_FALSE(mode_manager_get_short_press(&mm));
    ASSERT_FALSE(mode_manager_get_mode_toggled(&mm));

    /* Hold for 990 ms */
    for (int i = 0; i < 990; i++) {
        mode_manager_update(&mm, true, 1);
        ASSERT_FALSE(mode_manager_get_mode_toggled(&mm));
        ASSERT_FALSE(mode_manager_get_short_press(&mm));
    }

    /* Release at 990 ms */
    mode_manager_update(&mm, false, 1);

    /* Must emit short press event, mode must remain Media */
    ASSERT_EQ(mode_manager_get_mode(&mm), MODE_MEDIA);
    ASSERT_TRUE(mode_manager_get_short_press(&mm));
    ASSERT_FALSE(mode_manager_get_mode_toggled(&mm));

    /* Verify short press event is cleared */
    ASSERT_FALSE(mode_manager_get_short_press(&mm));

    return true;
}

bool test_mode_manager_long_press_at_threshold(void) {
    mode_manager_t mm;
    mode_manager_init(&mm, MODE_MEDIA, 1000);

    /* Hold for 999 ms */
    for (int i = 0; i < 999; i++) {
        mode_manager_update(&mm, true, 1);
    }
    ASSERT_FALSE(mode_manager_get_mode_toggled(&mm));
    ASSERT_EQ(mode_manager_get_mode(&mm), MODE_MEDIA);

    /* 1000th ms: threshold reached */
    mode_manager_update(&mm, true, 1);
    ASSERT_TRUE(mode_manager_get_mode_toggled(&mm));
    ASSERT_EQ(mode_manager_get_mode(&mm), MODE_MACRO);

    /* Continue holding for 200 ms more */
    for (int i = 0; i < 200; i++) {
        mode_manager_update(&mm, true, 1);
        ASSERT_FALSE(mode_manager_get_mode_toggled(&mm));
        ASSERT_FALSE(mode_manager_get_short_press(&mm));
    }

    /* Release button */
    mode_manager_update(&mm, false, 1);

    /* Crucial requirement: No short press (Play/Pause or Enter) upon releasing long press */
    ASSERT_FALSE(mode_manager_get_short_press(&mm));
    ASSERT_FALSE(mode_manager_get_mode_toggled(&mm));
    ASSERT_EQ(mode_manager_get_mode(&mm), MODE_MACRO);

    return true;
}

bool test_mode_manager_hold_lasting_several_seconds(void) {
    mode_manager_t mm;
    mode_manager_init(&mm, MODE_MEDIA, 1000);

    /* Hold for 5000 ms */
    int toggle_count = 0;
    for (int i = 1; i <= 5000; i++) {
        mode_manager_update(&mm, true, 1);
        if (mode_manager_get_mode_toggled(&mm)) {
            toggle_count++;
        }
        ASSERT_FALSE(mode_manager_get_short_press(&mm));
    }

    /* Exactly one toggle must occur during the entire 5000 ms hold */
    ASSERT_EQ(toggle_count, 1);
    ASSERT_EQ(mode_manager_get_mode(&mm), MODE_MACRO);

    /* Release */
    mode_manager_update(&mm, false, 1);
    ASSERT_FALSE(mode_manager_get_short_press(&mm));

    return true;
}

bool test_mode_manager_bidirectional_switching(void) {
    mode_manager_t mm;
    mode_manager_init(&mm, MODE_MEDIA, 1000);
    ASSERT_EQ(mode_manager_get_mode(&mm), MODE_MEDIA);

    /* 1. Long press: Media -> Macro */
    for (int i = 0; i < 1000; i++) {
        mode_manager_update(&mm, true, 1);
    }
    ASSERT_TRUE(mode_manager_get_mode_toggled(&mm));
    ASSERT_EQ(mode_manager_get_mode(&mm), MODE_MACRO);

    /* Release */
    mode_manager_update(&mm, false, 1);
    ASSERT_FALSE(mode_manager_get_short_press(&mm));

    /* 2. Second long press: Macro -> Media */
    for (int i = 0; i < 1000; i++) {
        mode_manager_update(&mm, true, 1);
    }
    ASSERT_TRUE(mode_manager_get_mode_toggled(&mm));
    ASSERT_EQ(mode_manager_get_mode(&mm), MODE_MEDIA);

    /* Release */
    mode_manager_update(&mm, false, 1);
    ASSERT_FALSE(mode_manager_get_short_press(&mm));

    return true;
}
