#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <stdint.h>

#define NUM_LANES       4
#define MAX_MISSES      5
#define MAX_SCORE       9999
#define IDLE_TIMEOUT_MS 30000

typedef enum {
    MODE_TITLE,
    MODE_GAME_A,
    MODE_GAME_B,
    MODE_CLOCK,
    MODE_GAME_OVER
} GameMode;

typedef enum {
    POS_LEFT,
    POS_RIGHT
} PlayerPos;

typedef struct {
    bool occupied;
    int  progress;
    int  lane;
} Pedestrian;

#define MAX_PEDESTRIANS 8

typedef struct {
    GameMode    mode;
    PlayerPos   player_pos;
    int         score;
    int         misses;
    bool        peel_left;
    bool        peel_right;
    Pedestrian  pedestrians[MAX_PEDESTRIANS];
    int         active_pedestrians;
    uint32_t    tick_interval_ms;
    uint32_t    last_tick;
    uint32_t    last_input_time;
    uint32_t    spawn_timer;
    uint32_t    spawn_interval_ms;
    bool        running;
} GameState;

void game_init(GameState *state);
void game_start(GameState *state, GameMode mode);
void game_update(GameState *state, uint32_t now_ms);
void game_move_left(GameState *state, uint32_t now_ms);
void game_move_right(GameState *state, uint32_t now_ms);
void game_reset(GameState *state);

#endif
