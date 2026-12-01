/**
 * @file status_led.c
 * @brief Implementation of Mode Status LED Driver
 */

#include "status_led.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"

void status_led_init(void) {
    gpio_init(PIN_STATUS_LED);
    gpio_set_dir(PIN_STATUS_LED, GPIO_OUT);
    gpio_put(PIN_STATUS_LED, false);
}

void status_led_update_mode(controller_mode_t mode) {
    if (mode == MODE_MACRO) {
        /* Macro Mode: LED is illuminated */
        gpio_put(PIN_STATUS_LED, true);
    } else {
        /* Media Mode: LED is extinguished */
        gpio_put(PIN_STATUS_LED, false);
    }
}

void status_led_set(bool on) {
    gpio_put(PIN_STATUS_LED, on);
}
