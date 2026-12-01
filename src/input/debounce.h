/**
 * @file debounce.h
 * @brief Deterministic Software Input Debouncer
 *
 * Provides contact-bounce suppression and edge event detection
 * using periodic deterministic time evaluation.
 */

#ifndef DEBOUNCE_H_
#define DEBOUNCE_H_

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Debouncer instance state tracking structure
 */
typedef struct {
    bool raw_state;         /**< Most recent raw sampled state (true = active/pressed) */
    bool candidate_state;   /**< Candidate state undergoing stability qualification */
    uint32_t stability_ms;  /**< Accumulated continuous stability duration in ms */
    bool stable_state;      /**< Current verified logical stable state */
    bool press_event;       /**< Single-shot event flag for verified press */
    bool release_event;     /**< Single-shot event flag for verified release */
    uint32_t threshold_ms;  /**< Required continuous stability threshold in ms */
} debouncer_t;

/**
 * @brief Initialize a debouncer instance with a specified stability threshold
 *
 * @param db Pointer to debouncer instance
 * @param threshold_ms Time in milliseconds required for a state transition to be accepted
 * @param initial_raw Initial logical state (true = active/pressed, false = released)
 */
void debouncer_init(debouncer_t *db, uint32_t threshold_ms, bool initial_raw);

/**
 * @brief Update the debouncer state with a new raw sample and elapsed time
 *
 * @param db Pointer to debouncer instance
 * @param raw_sample Current raw input sample (true = active/pressed, false = released)
 * @param elapsed_ms Elapsed time in milliseconds since the previous update (typically 1 ms)
 */
void debouncer_update(debouncer_t *db, bool raw_sample, uint32_t elapsed_ms);

/**
 * @brief Query and clear the single-shot press event flag
 *
 * @param db Pointer to debouncer instance
 * @return true if a verified press transition occurred since last query
 */
bool debouncer_get_press_event(debouncer_t *db);

/**
 * @brief Query and clear the single-shot release event flag
 *
 * @param db Pointer to debouncer instance
 * @return true if a verified release transition occurred since last query
 */
bool debouncer_get_release_event(debouncer_t *db);

/**
 * @brief Get the current qualified stable state without clearing events
 *
 * @param db Pointer to debouncer instance
 * @return true if stably pressed/active, false if stably released
 */
bool debouncer_is_pressed(const debouncer_t *db);

/**
 * @brief Reset the debouncer instance to an initial state
 *
 * @param db Pointer to debouncer instance
 * @param initial_raw Initial raw state
 */
void debouncer_reset(debouncer_t *db, bool initial_raw);

#ifdef __cplusplus
}
#endif

#endif /* DEBOUNCE_H_ */
