#include "clock.h"

void clock_init(ClockState *clk) {
    clk->hours = 12;
    clk->minutes = 0;
    clk->seconds = 0;
    clk->centiseconds = 0;
    clk->alarm_set = false;
    clk->alarm_hours = 0;
    clk->alarm_minutes = 0;
    clk->chrono_running = false;
    clk->chrono_start = 0;
    clk->chrono_elapsed = 0;
    clk->last_update = 0;
}

void clock_update(ClockState *clk, uint32_t now_ms) {
    if (clk->last_update == 0) {
        clk->last_update = now_ms;
        return;
    }

    uint32_t delta = now_ms - clk->last_update;
    if (delta < 1000)
        return;

    clk->last_update = now_ms;
    clk->seconds++;
    if (clk->seconds >= 60) {
        clk->seconds = 0;
        clk->minutes++;
        if (clk->minutes >= 60) {
            clk->minutes = 0;
            clk->hours++;
            if (clk->hours >= 24)
                clk->hours = 0;
        }
    }

    if (clk->chrono_running)
        clk->chrono_elapsed = now_ms - clk->chrono_start;
}

void clock_set_time(ClockState *clk, int hours, int minutes) {
    clk->hours = hours % 24;
    clk->minutes = minutes % 60;
    clk->seconds = 0;
}

void clock_set_alarm(ClockState *clk, int hours, int minutes) {
    clk->alarm_hours = hours % 24;
    clk->alarm_minutes = minutes % 60;
    clk->alarm_set = true;
}

void clock_toggle_alarm(ClockState *clk) {
    clk->alarm_set = !clk->alarm_set;
}

void clock_chrono_start(ClockState *clk, uint32_t now_ms) {
    if (!clk->chrono_running) {
        clk->chrono_start = now_ms - clk->chrono_elapsed;
        clk->chrono_running = true;
    }
}

void clock_chrono_stop(ClockState *clk, uint32_t now_ms) {
    if (clk->chrono_running) {
        clk->chrono_elapsed = now_ms - clk->chrono_start;
        clk->chrono_running = false;
    }
}

void clock_chrono_reset(ClockState *clk) {
    clk->chrono_elapsed = 0;
    clk->chrono_start = 0;
    clk->chrono_running = false;
}

bool clock_alarm_triggered(const ClockState *clk) {
    if (!clk->alarm_set)
        return false;
    return (clk->hours == clk->alarm_hours &&
            clk->minutes == clk->alarm_minutes &&
            clk->seconds == 0);
}
