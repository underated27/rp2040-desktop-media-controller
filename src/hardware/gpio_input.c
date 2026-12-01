/**
 * @file gpio_input.c
 * @brief Implementation of Hardware GPIO Initialization and Sampling
 */

#include "gpio_input.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"

void gpio_input_init(void) {
    /* Initialize Encoder Phase A and Phase B */
    gpio_init(PIN_ENCODER_A);
    gpio_set_dir(PIN_ENCODER_A, GPIO_IN);
    gpio_pull_up(PIN_ENCODER_A);

    gpio_init(PIN_ENCODER_B);
    gpio_set_dir(PIN_ENCODER_B, GPIO_IN);
    gpio_pull_up(PIN_ENCODER_B);

    /* Initialize Encoder Push Button */
    gpio_init(PIN_ENCODER_BTN);
    gpio_set_dir(PIN_ENCODER_BTN, GPIO_IN);
    gpio_pull_up(PIN_ENCODER_BTN);

    /* Initialize Mechanical Switches 1, 2, 3 */
    gpio_init(PIN_SWITCH_1);
    gpio_set_dir(PIN_SWITCH_1, GPIO_IN);
    gpio_pull_up(PIN_SWITCH_1);

    gpio_init(PIN_SWITCH_2);
    gpio_set_dir(PIN_SWITCH_2, GPIO_IN);
    gpio_pull_up(PIN_SWITCH_2);

    gpio_init(PIN_SWITCH_3);
    gpio_set_dir(PIN_SWITCH_3, GPIO_IN);
    gpio_pull_up(PIN_SWITCH_3);
}

bool gpio_input_read_switch(uint8_t switch_idx) {
    uint pin;
    switch (switch_idx) {
        case 1:
            pin = PIN_SWITCH_1;
            break;
        case 2:
            pin = PIN_SWITCH_2;
            break;
        case 3:
            pin = PIN_SWITCH_3;
            break;
        default:
            return false;
    }

    /* Active-low logic: switch contacts ground the pin */
    return (gpio_get(pin) == 0);
}

bool gpio_input_read_encoder_btn(void) {
    /* Active-low: button pressed pulls pin to GND */
    return (gpio_get(PIN_ENCODER_BTN) == 0);
}

void gpio_input_read_encoder_phases(bool *phase_a, bool *phase_b) {
    if (phase_a != NULL) {
        *phase_a = (gpio_get(PIN_ENCODER_A) != 0);
    }
    if (phase_b != NULL) {
        *phase_b = (gpio_get(PIN_ENCODER_B) != 0);
    }
}
