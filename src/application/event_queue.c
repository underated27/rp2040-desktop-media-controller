/**
 * @file event_queue.c
 * @brief Implementation of Bounded Ring-Buffer Event Queue
 */

#include "event_queue.h"

void event_queue_init(event_queue_t *q) {
    if (q == NULL) {
        return;
    }
    q->head = 0;
    q->tail = 0;
    q->count = 0;
    q->overflow_count = 0;
}

bool event_queue_push(event_queue_t *q, const event_t *ev) {
    if (q == NULL || ev == NULL) {
        return false;
    }

    bool overflow = false;
    if (q->count >= EVENT_QUEUE_CAPACITY) {
        /* Buffer full: advance tail to drop oldest event */
        q->tail = (q->tail + 1) % EVENT_QUEUE_CAPACITY;
        q->count--;
        q->overflow_count++;
        overflow = true;
    }

    q->buffer[q->head] = *ev;
    q->head = (q->head + 1) % EVENT_QUEUE_CAPACITY;
    q->count++;

    return !overflow;
}

bool event_queue_pop(event_queue_t *q, event_t *ev) {
    if (q == NULL || ev == NULL || q->count == 0) {
        return false;
    }

    *ev = q->buffer[q->tail];
    q->tail = (q->tail + 1) % EVENT_QUEUE_CAPACITY;
    q->count--;

    return true;
}

bool event_queue_is_empty(const event_queue_t *q) {
    if (q == NULL) {
        return true;
    }
    return (q->count == 0);
}

size_t event_queue_get_count(const event_queue_t *q) {
    if (q == NULL) {
        return 0;
    }
    return q->count;
}

uint32_t event_queue_get_overflow_count(const event_queue_t *q) {
    if (q == NULL) {
        return 0;
    }
    return q->overflow_count;
}

void event_queue_clear(event_queue_t *q) {
    if (q == NULL) {
        return;
    }
    q->head = 0;
    q->tail = 0;
    q->count = 0;
}
