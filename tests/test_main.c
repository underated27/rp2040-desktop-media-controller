/**
 * @file test_main.c
 * @brief Master Test Runner for Host-Side Automated Unit Tests
 *
 * Executes all 25 existing scenarios including debounce qualification,
 * quadrature decoding, detent accumulation, mode switching, control mapping,
 * HID report sequencing, and queue overflow recovery.
 */

#include "test_framework.h"

int g_tests_run = 0;
int g_tests_passed = 0;
int g_tests_failed = 0;

/* Debounce Test Declarations */
extern bool test_debounce_single_clean_press_and_release(void);
extern bool test_debounce_noisy_press_bounce_suppression(void);
extern bool test_debounce_button_held_continuously(void);
extern bool test_debounce_two_separate_presses_with_release(void);
extern bool test_debounce_timer_step_variations(void);

/* Encoder Test Declarations */
extern bool test_encoder_lookup_table_all_16_entries(void);
extern bool test_encoder_complete_clockwise_rotation(void);
extern bool test_encoder_complete_counterclockwise_rotation(void);
extern bool test_encoder_partial_rotation_no_detent(void);
extern bool test_encoder_bounce_and_invalid_transitions(void);
extern bool test_encoder_multiple_consecutive_detents(void);
extern bool test_encoder_direction_inversion(void);

/* Mode Manager Test Declarations */
extern bool test_mode_manager_short_press_below_threshold(void);
extern bool test_mode_manager_long_press_at_threshold(void);
extern bool test_mode_manager_hold_lasting_several_seconds(void);
extern bool test_mode_manager_bidirectional_switching(void);

/* Control Mapping Test Declarations */
extern bool test_control_mapping_media_mode(void);
extern bool test_control_mapping_macro_mode(void);

/* Event Queue Test Declarations */
extern bool test_event_queue_fifo_order(void);
extern bool test_event_queue_saturation_and_overflow_policy(void);
extern bool test_event_queue_rapid_interleaved_bursts(void);

/* HID Report Logic Test Declarations */
extern bool test_hid_consumer_press_release_sequence(void);
extern bool test_hid_keyboard_ctrl_c_and_ctrl_v_sequences(void);
extern bool test_hid_events_buffered_when_usb_unmounted(void);
extern bool test_hid_repeated_mount_unmount_cycling(void);

int main(void) {
    printf("=================================================================\n");
    printf("   DUAL-MODE USB HID MEDIA CONTROLLER - UNIT TEST SUITE\n");
    printf("=================================================================\n");

    /* 1. Debounce Suite */
    TEST_SUITE_START("Software Debouncing");
    RUN_TEST(test_debounce_single_clean_press_and_release);
    RUN_TEST(test_debounce_noisy_press_bounce_suppression);
    RUN_TEST(test_debounce_button_held_continuously);
    RUN_TEST(test_debounce_two_separate_presses_with_release);
    RUN_TEST(test_debounce_timer_step_variations);

    /* 2. Quadrature Encoder Suite */
    TEST_SUITE_START("Rotary Encoder Quadrature Decoder");
    RUN_TEST(test_encoder_lookup_table_all_16_entries);
    RUN_TEST(test_encoder_complete_clockwise_rotation);
    RUN_TEST(test_encoder_complete_counterclockwise_rotation);
    RUN_TEST(test_encoder_partial_rotation_no_detent);
    RUN_TEST(test_encoder_bounce_and_invalid_transitions);
    RUN_TEST(test_encoder_multiple_consecutive_detents);
    RUN_TEST(test_encoder_direction_inversion);

    /* 3. Long-Press and Mode State Machine Suite */
    TEST_SUITE_START("Mode State Machine & Long-Press Controller");
    RUN_TEST(test_mode_manager_short_press_below_threshold);
    RUN_TEST(test_mode_manager_long_press_at_threshold);
    RUN_TEST(test_mode_manager_hold_lasting_several_seconds);
    RUN_TEST(test_mode_manager_bidirectional_switching);

    /* 4. Control Mapping Suite */
    TEST_SUITE_START("Control Mapping (Media & Macro Modes)");
    RUN_TEST(test_control_mapping_media_mode);
    RUN_TEST(test_control_mapping_macro_mode);

    /* 5. Event Queue Suite */
    TEST_SUITE_START("Bounded Ring-Buffer Event Queue");
    RUN_TEST(test_event_queue_fifo_order);
    RUN_TEST(test_event_queue_saturation_and_overflow_policy);
    RUN_TEST(test_event_queue_rapid_interleaved_bursts);

    /* 6. HID Logic and USB Mount Simulation */
    TEST_SUITE_START("USB HID Report Sequences & Mount Simulation");
    RUN_TEST(test_hid_consumer_press_release_sequence);
    RUN_TEST(test_hid_keyboard_ctrl_c_and_ctrl_v_sequences);
    RUN_TEST(test_hid_events_buffered_when_usb_unmounted);
    RUN_TEST(test_hid_repeated_mount_unmount_cycling);

    /* Summary Report */
    printf("\n=================================================================\n");
    printf("   TEST EXECUTION SUMMARY\n");
    printf("=================================================================\n");
    printf("  Total Tests Executed : %d\n", g_tests_run);
    printf("  Total Passed         : %d\n", g_tests_passed);
    printf("  Total Failed         : %d\n", g_tests_failed);
    printf("=================================================================\n");

    if (g_tests_failed > 0) {
        printf("RESULT: [FAIL] - %d test(s) failed!\n", g_tests_failed);
        return 1;
    } else {
        printf("RESULT: [PASS] - All test cases passed successfully.\n");
        return 0;
    }
}
