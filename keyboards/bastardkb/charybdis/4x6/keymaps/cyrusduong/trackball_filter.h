// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include "pointing_device.h"

typedef enum {
    FILTER_OFF,
    FILTER_LIGHT,
    FILTER_MEDIUM,
    FILTER_FIRM,
} filter_mode_t;

typedef struct {
    uint8_t  start_counts, start_ms;
    uint8_t  brake_counts;
    uint16_t brake_ms;
} filter_profile_t;

static const filter_profile_t filter_profiles[] = {
    //                 start     brake
    [FILTER_LIGHT]  = {2, 20,    4, 350},
    [FILTER_MEDIUM] = {2, 12,    5, 500},
    [FILTER_FIRM]   = {3, 20,    6, 600},
};

enum {
    FILTER_WINDOW_MS = 20, // At most one report per ms on this board.
    FILTER_IDLE_MS = 45,
    FLICK_COUNTS = 10,     // One fast X/Y report arms the next catch.
    FLICK_EXPIRY_MS = 900,
    CATCH_GAP_MS = 12,
    BRAKE_WINDOW_MS = 12,
};

typedef struct {
    uint32_t time;
    mouse_xy_report_t x, y;
} motion_sample_t;

typedef struct {
    motion_sample_t samples[FILTER_WINDOW_MS];
    uint32_t last_motion;
    uint32_t phase_start;
    enum { ROLL_NORMAL, ROLL_FLICK, ROLL_BRAKING } phase;
    uint8_t next, count;
    bool moving;
} motion_filter_t;

static void close_motion_gate(motion_filter_t *filter) {
    filter->moving = false;
    filter->count = 0;
    filter->next = 0;
}

static void reset_motion_filter(motion_filter_t *filter) {
    close_motion_gate(filter);
    filter->phase = ROLL_NORMAL;
}

static report_mouse_t filter_motion(motion_filter_t *filter, filter_mode_t mode, report_mouse_t report, uint32_t now) {
    if (mode == FILTER_OFF) {
        reset_motion_filter(filter);
        return report;
    }
    const filter_profile_t *profile = &filter_profiles[mode];
    const uint32_t gap = now - filter->last_motion;
    const uint32_t elapsed = now - filter->phase_start;
    if (filter->phase == ROLL_BRAKING && elapsed >= profile->brake_ms) {
        // Never carry a rejected wobble into the wider normal start window.
        if (!filter->moving) {
            close_motion_gate(filter);
        }
        filter->phase = ROLL_NORMAL;
    } else if (filter->phase == ROLL_FLICK && (elapsed >= FLICK_EXPIRY_MS || gap >= FILTER_IDLE_MS)) {
        filter->phase = ROLL_NORMAL;
    }
    if (gap >= FILTER_IDLE_MS) {
        close_motion_gate(filter);
    }
    if (!report.x && !report.y) {
        return report; // Empty polls neither start a brake nor extend motion.
    }

    int32_t x = report.x, y = report.y;
    if (x * x + y * y >= FLICK_COUNTS * FLICK_COUNTS) {
        // Cancel the brake without adding any buffered shake to the new flick.
        if (filter->phase == ROLL_BRAKING) {
            filter->moving = true;
        }
        filter->phase = ROLL_FLICK;
        filter->phase_start = now;
    } else if (filter->phase == ROLL_FLICK && gap >= CATCH_GAP_MS) {
        // A short pause after a fast roll is a likely thumb catch. Re-arm
        // once, without raising the threshold for ordinary slow movements.
        close_motion_gate(filter);
        filter->phase = ROLL_BRAKING;
        filter->phase_start = now;
    }

    filter->last_motion = now;
    if (filter->moving) {
        return report;
    }

    const bool braking = filter->phase == ROLL_BRAKING;
    const uint8_t window = braking ? BRAKE_WINDOW_MS : profile->start_ms;
    const uint8_t threshold = braking ? profile->brake_counts : profile->start_counts;
    // Sum signed displacement, not distance: a +1/-1 wobble cancels out.
    for (uint8_t i = 0; i < filter->count; ++i) {
        const motion_sample_t *sample = &filter->samples[i];
        if (now - sample->time <= window) {
            x += sample->x;
            y += sample->y;
        }
    }
    if (x * x + y * y >= threshold * threshold) {
        // Release once, then pass through until idle or a new catch.
        filter->moving = true;
        report.x = CONSTRAIN_HID_XY(x);
        report.y = CONSTRAIN_HID_XY(y);
    } else {
        filter->samples[filter->next] = (motion_sample_t){now, report.x, report.y};
        filter->next = (filter->next + 1) % FILTER_WINDOW_MS;
        if (filter->count < FILTER_WINDOW_MS) {
            ++filter->count;
        }
        report.x = report.y = 0;
    }
    return report;
}
