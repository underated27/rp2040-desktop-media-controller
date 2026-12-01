/**
 * @file test_event_queue.c
 * @brief Unit Tests for Bounded Ring-Buffer Event Queue
 */

#include "test_framework.h"
#include "../src/application/event_queue.h"

bool test_event_queue_fifo_order(void) {
    event_queue_t q;
    event_queue_init(&q);

    ASSERT_TRUE(event_queue_is_empty(&q));
    ASSERT_EQ(event_queue_get_count(&q), 0);

    event_t e1 = { .type = EVENT_SWITCH_1_PRESS, .value = 10 };
    event_t e2 = { .type = EVENT_SWITCH_2_PRESS, .value = 20 };
    event_t e3 = { .type = EVENT_ENCODER_CW,     .value = 30 };

    ASSERT_TRUE(event_queue_push(&q, &e1));
    ASSERT_TRUE(event_queue_push(&q, &e2));
    ASSERT_TRUE(event_queue_push(&q, &e3));

    ASSERT_FALSE(event_queue_is_empty(&q));
    ASSERT_EQ(event_queue_get_count(&q), 3);

    event_t out;
    ASSERT_TRUE(event_queue_pop(&q, &out));
    ASSERT_EQ(out.type, EVENT_SWITCH_1_PRESS);
    ASSERT_EQ(out.value, 10);

    ASSERT_TRUE(event_queue_pop(&q, &out));
    ASSERT_EQ(out.type, EVENT_SWITCH_2_PRESS);
    ASSERT_EQ(out.value, 20);

    ASSERT_TRUE(event_queue_pop(&q, &out));
    ASSERT_EQ(out.type, EVENT_ENCODER_CW);
    ASSERT_EQ(out.value, 30);

    ASSERT_TRUE(event_queue_is_empty(&q));
    ASSERT_FALSE(event_queue_pop(&q, &out));

    return true;
}

bool test_event_queue_saturation_and_overflow_policy(void) {
    event_queue_t q;
    event_queue_init(&q);

    /* Fill exactly to capacity (32 items) */
    for (int i = 0; i < EVENT_QUEUE_CAPACITY; i++) {
        event_t ev = { .type = EVENT_ENCODER_CW, .value = (int16_t)i };
        bool ok = event_queue_push(&q, &ev);
        ASSERT_TRUE(ok);
    }

    ASSERT_EQ(event_queue_get_count(&q), EVENT_QUEUE_CAPACITY);
    ASSERT_EQ(event_queue_get_overflow_count(&q), 0);

    /* Push 5 additional items: should trigger bounded overwrite without corruption */
    for (int i = 0; i < 5; i++) {
        event_t ev = { .type = EVENT_SWITCH_1_PRESS, .value = (int16_t)(100 + i) };
        bool ok = event_queue_push(&q, &ev);
        ASSERT_FALSE(ok); /* reports that an overflow drop occurred */
    }

    ASSERT_EQ(event_queue_get_count(&q), EVENT_QUEUE_CAPACITY);
    ASSERT_EQ(event_queue_get_overflow_count(&q), 5);

    /* The first 5 original items (values 0..4) were dropped.
     * The next items popped should start from 5. */
    event_t out;
    ASSERT_TRUE(event_queue_pop(&q, &out));
    ASSERT_EQ(out.value, 5);

    /* Drain remainder */
    size_t drained = 1;
    while (event_queue_pop(&q, &out)) {
        drained++;
    }
    ASSERT_EQ(drained, EVENT_QUEUE_CAPACITY);
    ASSERT_TRUE(event_queue_is_empty(&q));

    return true;
}

bool test_event_queue_rapid_interleaved_bursts(void) {
    event_queue_t q;
    event_queue_init(&q);

    /* Interleave pushes and pops */
    for (int round = 0; round < 20; round++) {
        event_t in1 = { .type = EVENT_SWITCH_1_PRESS, .value = (int16_t)round };
        event_t in2 = { .type = EVENT_SWITCH_2_PRESS, .value = (int16_t)(round * 2) };
        event_queue_push(&q, &in1);
        event_queue_push(&q, &in2);

        event_t out;
        ASSERT_TRUE(event_queue_pop(&q, &out));
        ASSERT_EQ(out.type, EVENT_SWITCH_1_PRESS);
        ASSERT_EQ(out.value, round);

        ASSERT_TRUE(event_queue_pop(&q, &out));
        ASSERT_EQ(out.type, EVENT_SWITCH_2_PRESS);
        ASSERT_EQ(out.value, round * 2);
    }

    ASSERT_TRUE(event_queue_is_empty(&q));
    return true;
}
