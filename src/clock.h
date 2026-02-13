#ifndef CLOCK_H
#define CLOCK_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    int      hours;
    int      minutes;
    int      seconds;
    int      centiseconds;
    bool     alarm_set;
    int      alarm_hours;
    int      alarm_minutes;
    bool     chrono_running;
    uint32_t chrono_start;
    uint32_t chrono_elapsed;
    uint32_t last_update;
} ClockState;

void clock_init(ClockState *clk);
void clock_update(ClockState *clk, uint32_t now_ms);
void clock_set_time(ClockState *clk, int hours, int minutes);
void clock_set_alarm(ClockState *clk, int hours, int minutes);
void clock_toggle_alarm(ClockState *clk);
void clock_chrono_start(ClockState *clk, uint32_t now_ms);
void clock_chrono_stop(ClockState *clk, uint32_t now_ms);
void clock_chrono_reset(ClockState *clk);
bool clock_alarm_triggered(const ClockState *clk);

#endif
