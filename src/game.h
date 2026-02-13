#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <stdint.h>

#define MAX_MISSES      5
#define MAX_SCORE       9999
#define IDLE_TIMEOUT_MS 30000

#define NUM_PEELS       4
#define STEPS_PER_PATH  4

typedef enum {
    MODE_TITLE,
    MODE_GAME_A,
    MODE_GAME_B,
    MODE_CLOCK,
    MODE_GAME_OVER
} GameMode;

typedef enum {
    POS_UPPER_LEFT  = 0,
    POS_UPPER_RIGHT = 1,
    POS_LOWER_LEFT  = 2,
    POS_LOWER_RIGHT = 3
} PlayerPos;

typedef enum {
    PED_INACTIVE,
    PED_WALKING,
    PED_SAFE,
    PED_SLIPPED
} PedState;

typedef struct {
    PedState state;
    int      peel_target;
    int      step;
    bool     from_left;
} Pedestrian;

#define MAX_PEDESTRIANS 8

typedef struct {
    GameMode    mode;
    PlayerPos   player_pos;
    int         score;
    int         misses;
    Pedestrian  peds[MAX_PEDESTRIANS];
    uint32_t    tick_interval_ms;
    uint32_t    last_tick;
    uint32_t    last_input_time;
    uint32_t    spawn_timer;
    uint32_t    spawn_interval_ms;
    uint32_t    slip_anim_timer;
    int         slip_anim_peel;
    bool        running;
} GameState;

void game_init(GameState *state);
void game_start(GameState *state, GameMode mode);
void game_update(GameState *state, uint32_t now_ms);
void game_move(GameState *state, PlayerPos pos, uint32_t now_ms);
void game_reset(GameState *state);

#endif
