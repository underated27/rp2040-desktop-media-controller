/**
 * @file event_queue.h
 * @brief Bounded Ring-Buffer Event Queue for Input and Mode Events
 *
 * Provides deterministic, non-blocking buffering between periodic
 * input sampling and USB HID report dispatching.
 */

#ifndef EVENT_QUEUE_H_
#define EVENT_QUEUE_H_

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Maximum number of buffered events in the ring buffer */
#define EVENT_QUEUE_CAPACITY 32

/**
 * @brief Enumeration of internal system event types
 */
typedef enum {
    EVENT_NONE = 0,
    EVENT_SWITCH_1_PRESS,
    EVENT_SWITCH_2_PRESS,
    EVENT_SWITCH_3_PRESS,
    EVENT_ENCODER_CW,
    EVENT_ENCODER_CCW,
    EVENT_ENCODER_SHORT_PRESS,
    EVENT_MODE_CHANGED
} event_type_t;

/**
 * @brief System event container
 */
typedef struct {
    event_type_t type;      /**< Type of the recorded event */
    int16_t value;          /**< Associated event value (e.g. detent count, mode enum) */
    uint32_t timestamp_ms;  /**< Timestamp when the event was recorded */
} event_t;

/**
 * @brief Ring buffer queue structure
 */
typedef struct {
    event_t buffer[EVENT_QUEUE_CAPACITY];
    size_t head;            /**< Write index */
    size_t tail;            /**< Read index */
    size_t count;           /**< Current number of elements stored */
    uint32_t overflow_count;/**< Number of events dropped due to buffer saturation */
} event_queue_t;

/**
 * @brief Initialize an event queue instance
 *
 * @param q Pointer to queue instance
 */
void event_queue_init(event_queue_t *q);

/**
 * @brief Push an event into the queue
 *
 * If the queue is full, the oldest event is discarded, overflow_count is incremented,
 * and the new event is inserted (lossy saturation policy preventing stall).
 *
 * @param q Pointer to queue instance
 * @param ev Event to enqueue
 * @return true if enqueued without drop, false if overflow occurred
 */
bool event_queue_push(event_queue_t *q, const event_t *ev);

/**
 * @brief Pop an event from the queue
 *
 * @param q Pointer to queue instance
 * @param ev Pointer where popped event is stored
 * @return true if an event was popped, false if queue was empty
 */
bool event_queue_pop(event_queue_t *q, event_t *ev);

/**
 * @brief Check if the queue is empty
 *
 * @param q Pointer to queue instance
 * @return true if empty
 */
bool event_queue_is_empty(const event_queue_t *q);

/**
 * @brief Get the current number of items in the queue
 *
 * @param q Pointer to queue instance
 * @return size_t Count of items
 */
size_t event_queue_get_count(const event_queue_t *q);

/**
 * @brief Get total number of dropped events since initialization
 *
 * @param q Pointer to queue instance
 * @return uint32_t Dropped event count
 */
uint32_t event_queue_get_overflow_count(const event_queue_t *q);

/**
 * @brief Clear all events and reset indices
 *
 * @param q Pointer to queue instance
 */
void event_queue_clear(event_queue_t *q);

#ifdef __cplusplus
}
#endif

#endif /* EVENT_QUEUE_H_ */
