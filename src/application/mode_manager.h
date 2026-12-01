/**
 * @file mode_manager.h
 * @brief Dual-Mode State Machine and Long-Press Controller
 *
 * Manages operating modes (Media Mode vs Macro Mode), timing of encoder
 * button presses, long-press latching, and clean mode transitions.
 */

#ifndef MODE_MANAGER_H_
#define MODE_MANAGER_H_

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Operating modes supported by the controller
 */
typedef enum {
    MODE_MEDIA = 0,     /**< Media Playback Control Mode */
    MODE_MACRO = 1      /**< Desktop Shortcuts and Productivity Mode */
} controller_mode_t;

/**
 * @brief Button hold state machine phases
 */
typedef enum {
    BTN_STATE_IDLE = 0,
    BTN_STATE_PRESSED_WAIT_LONG,
    BTN_STATE_LONG_LATCHED
} button_phase_t;

/**
 * @brief Mode manager state tracking structure
 */
typedef struct {
    controller_mode_t current_mode;     /**< Currently active operating mode */
    button_phase_t button_phase;        /**< Encoder button press-phase tracker */
    uint32_t hold_duration_ms;          /**< Elapsed time button has been held */
    uint32_t long_press_threshold_ms;   /**< Threshold required to trigger mode toggle */
    bool short_press_event;             /**< Flag raised on valid short press release */
    bool mode_toggled_event;            /**< Flag raised when mode toggle occurs */
} mode_manager_t;

/**
 * @brief Initialize the mode manager
 *
 * @param mm Pointer to mode manager instance
 * @param initial_mode Initial mode (typically MODE_MEDIA)
 * @param long_press_threshold_ms Threshold in ms for long press (e.g. 1000 ms)
 */
void mode_manager_init(mode_manager_t *mm, controller_mode_t initial_mode,
                       uint32_t long_press_threshold_ms);

/**
 * @brief Periodic update function for encoder button state
 *
 * @param mm Pointer to mode manager instance
 * @param is_pressed Current debounced state of encoder button (true = held)
 * @param elapsed_ms Elapsed time in milliseconds since previous update
 */
void mode_manager_update(mode_manager_t *mm, bool is_pressed, uint32_t elapsed_ms);

/**
 * @brief Get the currently active mode
 *
 * @param mm Pointer to mode manager instance
 * @return controller_mode_t Active mode
 */
controller_mode_t mode_manager_get_mode(const mode_manager_t *mm);

/**
 * @brief Explicitly set the operating mode (clears hold phase)
 *
 * @param mm Pointer to mode manager instance
 * @param new_mode Target mode
 */
void mode_manager_set_mode(mode_manager_t *mm, controller_mode_t new_mode);

/**
 * @brief Query and clear the short press event flag
 *
 * @param mm Pointer to mode manager instance
 * @return true if a valid short press occurred
 */
bool mode_manager_get_short_press(mode_manager_t *mm);

/**
 * @brief Query and clear the mode toggled event flag
 *
 * @param mm Pointer to mode manager instance
 * @return true if a mode switch occurred
 */
bool mode_manager_get_mode_toggled(mode_manager_t *mm);

/**
 * @brief Get human-readable name of an operating mode
 *
 * @param mode Mode enum
 * @return const char* String description ("Media Mode" or "Macro Mode")
 */
const char* mode_manager_get_mode_name(controller_mode_t mode);

#ifdef __cplusplus
}
#endif

#endif /* MODE_MANAGER_H_ */
