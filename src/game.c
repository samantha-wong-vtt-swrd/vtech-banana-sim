#include "game.h"
#include <stdlib.h>
#include <string.h>

static void spawn_pedestrian(GameState *state) {
    if (state->active_pedestrians >= MAX_PEDESTRIANS)
        return;

    for (int i = 0; i < MAX_PEDESTRIANS; i++) {
        if (!state->pedestrians[i].occupied) {
            state->pedestrians[i].occupied = true;
            state->pedestrians[i].progress = 0;
            state->pedestrians[i].lane = rand() % NUM_LANES;
            state->active_pedestrians++;
            return;
        }
    }
}

void game_init(GameState *state) {
    memset(state, 0, sizeof(GameState));
    state->mode = MODE_TITLE;
    state->running = true;
    state->peel_left = true;
    state->peel_right = true;
}

void game_start(GameState *state, GameMode mode) {
    state->mode = mode;
    state->score = 0;
    state->misses = 0;
    state->player_pos = POS_LEFT;
    state->active_pedestrians = 0;
    state->peel_left = true;
    state->peel_right = true;
    memset(state->pedestrians, 0, sizeof(state->pedestrians));

    if (mode == MODE_GAME_A) {
        state->tick_interval_ms = 500;
        state->spawn_interval_ms = 2000;
    } else {
        state->tick_interval_ms = 300;
        state->spawn_interval_ms = 1200;
    }

    state->last_tick = 0;
    state->spawn_timer = 0;
}

void game_update(GameState *state, uint32_t now_ms) {
    if (state->mode != MODE_GAME_A && state->mode != MODE_GAME_B)
        return;

    if (now_ms - state->last_input_time > IDLE_TIMEOUT_MS) {
        state->mode = MODE_CLOCK;
        return;
    }

    if (now_ms - state->spawn_timer >= state->spawn_interval_ms) {
        spawn_pedestrian(state);
        state->spawn_timer = now_ms;
    }

    if (now_ms - state->last_tick < state->tick_interval_ms)
        return;

    state->last_tick = now_ms;

    for (int i = 0; i < MAX_PEDESTRIANS; i++) {
        if (!state->pedestrians[i].occupied)
            continue;

        state->pedestrians[i].progress++;

        int lane = state->pedestrians[i].lane;
        bool on_left_side = (lane < NUM_LANES / 2);
        bool peel_active = on_left_side ? state->peel_left : state->peel_right;
        bool player_covering;

        if (on_left_side)
            player_covering = (state->player_pos == POS_LEFT);
        else
            player_covering = (state->player_pos == POS_RIGHT);

        if (state->pedestrians[i].progress >= 3 && peel_active) {
            if (player_covering) {
                if (state->score < MAX_SCORE)
                    state->score++;
            } else {
                state->misses++;
            }
            state->pedestrians[i].occupied = false;
            state->active_pedestrians--;
        } else if (state->pedestrians[i].progress >= 5) {
            state->pedestrians[i].occupied = false;
            state->active_pedestrians--;
        }
    }

    if (state->misses >= MAX_MISSES)
        state->mode = MODE_GAME_OVER;

    if (state->score >= 200 && state->score % 200 == 0) {
        uint32_t new_spawn = state->spawn_interval_ms - 100;
        if (new_spawn >= 400)
            state->spawn_interval_ms = new_spawn;
        uint32_t new_tick = state->tick_interval_ms - 20;
        if (new_tick >= 150)
            state->tick_interval_ms = new_tick;
    }
}

void game_move_left(GameState *state, uint32_t now_ms) {
    state->player_pos = POS_LEFT;
    state->last_input_time = now_ms;
}

void game_move_right(GameState *state, uint32_t now_ms) {
    state->player_pos = POS_RIGHT;
    state->last_input_time = now_ms;
}

void game_reset(GameState *state) {
    GameMode prev = state->mode;
    game_init(state);
    state->mode = prev == MODE_GAME_OVER ? MODE_TITLE : prev;
}
