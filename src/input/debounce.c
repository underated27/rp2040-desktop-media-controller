/**
 * @file debounce.c
 * @brief Implementation of Deterministic Software Input Debouncer
 */

#include "debounce.h"
#include <string.h>

void debouncer_init(debouncer_t *db, uint32_t threshold_ms, bool initial_raw) {
    if (db == NULL) {
        return;
    }
    db->raw_state = initial_raw;
    db->candidate_state = initial_raw;
    db->stability_ms = 0;
    db->stable_state = initial_raw;
    db->press_event = false;
    db->release_event = false;
    db->threshold_ms = (threshold_ms > 0) ? threshold_ms : 1;
}

void debouncer_update(debouncer_t *db, bool raw_sample, uint32_t elapsed_ms) {
    if (db == NULL) {
        return;
    }

    db->raw_state = raw_sample;

    /* If raw matches stable state, any candidate oscillation is cancelled */
    if (raw_sample == db->stable_state) {
        db->candidate_state = db->stable_state;
        db->stability_ms = 0;
        return;
    }

    /* Raw differs from current stable state: evaluate candidate transition */
    if (raw_sample == db->candidate_state) {
        /* Candidate is persistently held: accumulate stability time */
        db->stability_ms += elapsed_ms;

        if (db->stability_ms >= db->threshold_ms) {
            /* Qualification threshold reached: commit transition */
            db->stable_state = db->candidate_state;
            db->stability_ms = 0;

            if (db->stable_state) {
                db->press_event = true;
            } else {
                db->release_event = true;
            }
        }
    } else {
        /* Raw switched to a new candidate: reset counter and track new candidate */
        db->candidate_state = raw_sample;
        db->stability_ms = elapsed_ms;

        /* If threshold is very low (e.g. <= elapsed_ms), qualify immediately */
        if (db->stability_ms >= db->threshold_ms) {
            db->stable_state = db->candidate_state;
            db->stability_ms = 0;

            if (db->stable_state) {
                db->press_event = true;
            } else {
                db->release_event = true;
            }
        }
    }
}

bool debouncer_get_press_event(debouncer_t *db) {
    if (db == NULL) {
        return false;
    }
    bool event = db->press_event;
    db->press_event = false;
    return event;
}

bool debouncer_get_release_event(debouncer_t *db) {
    if (db == NULL) {
        return false;
    }
    bool event = db->release_event;
    db->release_event = false;
    return event;
}

bool debouncer_is_pressed(const debouncer_t *db) {
    if (db == NULL) {
        return false;
    }
    return db->stable_state;
}

void debouncer_reset(debouncer_t *db, bool initial_raw) {
    debouncer_init(db, db ? db->threshold_ms : 10, initial_raw);
}
