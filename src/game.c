#include "game.h"
#include <stdlib.h>
#include <string.h>

static bool path_is_left(int path) {
    return path == 0 || path == 2;
}

static void spawn_pedestrian(GameState *state, uint32_t now_ms) {
    (void)now_ms;
    for (int i = 0; i < MAX_PEDESTRIANS; i++) {
        if (state->peds[i].state == PED_INACTIVE) {
            state->peds[i].state = PED_WALKING;
            state->peds[i].path = rand() % NUM_PATHS;
            state->peds[i].step = 0;
            state->peds[i].from_left = (rand() % 2 == 0);
            return;
        }
    }
}

void game_init(GameState *state) {
    memset(state, 0, sizeof(GameState));
    state->mode = MODE_TITLE;
    state->running = true;
    state->slip_anim_path = -1;
}

void game_start(GameState *state, GameMode mode) {
    state->mode = mode;
    state->score = 0;
    state->misses = 0;
    state->player_pos = POS_LEFT;
    state->slip_anim_path = -1;
    state->slip_anim_timer = 0;
    memset(state->peds, 0, sizeof(state->peds));

    if (mode == MODE_GAME_A) {
        state->tick_interval_ms = 600;
        state->spawn_interval_ms = 1800;
    } else {
        state->tick_interval_ms = 400;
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

    if (state->slip_anim_path >= 0) {
        if (now_ms - state->slip_anim_timer > 400) {
            state->slip_anim_path = -1;
        }
        return;
    }

    if (now_ms - state->spawn_timer >= state->spawn_interval_ms) {
        spawn_pedestrian(state, now_ms);
        state->spawn_timer = now_ms;
    }

    if (now_ms - state->last_tick < state->tick_interval_ms)
        return;

    state->last_tick = now_ms;

    for (int i = 0; i < MAX_PEDESTRIANS; i++) {
        if (state->peds[i].state != PED_WALKING)
            continue;

        state->peds[i].step++;

        if (state->peds[i].step >= STEPS_PER_PATH) {
            int path = state->peds[i].path;
            bool need_left = path_is_left(path);
            bool player_covering = need_left
                ? (state->player_pos == POS_LEFT)
                : (state->player_pos == POS_RIGHT);

            if (player_covering) {
                state->peds[i].state = PED_SAFE;
                if (state->score < MAX_SCORE)
                    state->score++;
            } else {
                state->peds[i].state = PED_SLIPPED;
                state->misses++;
                state->slip_anim_path = path;
                state->slip_anim_timer = now_ms;
            }
        }
    }

    for (int i = 0; i < MAX_PEDESTRIANS; i++) {
        if (state->peds[i].state == PED_SAFE ||
            state->peds[i].state == PED_SLIPPED) {
            state->peds[i].state = PED_INACTIVE;
        }
    }

    if (state->misses >= MAX_MISSES)
        state->mode = MODE_GAME_OVER;

    if (state->score > 0 && state->score % 100 == 0) {
        uint32_t new_spawn = state->spawn_interval_ms - 50;
        if (new_spawn >= 600)
            state->spawn_interval_ms = new_spawn;
        uint32_t new_tick = state->tick_interval_ms - 20;
        if (new_tick >= 200)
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
