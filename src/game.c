#include "game.h"
#include <stdlib.h>
#include <string.h>

static void spawn_pedestrian(GameState *state) {
    for (int i = 0; i < MAX_PEDESTRIANS; i++) {
        if (state->peds[i].state == PED_INACTIVE) {
            state->peds[i].state = PED_WALKING;
            state->peds[i].peel_target = rand() % NUM_PEELS;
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
    state->slip_anim_peel = -1;
}

void game_start(GameState *state, GameMode mode) {
    state->mode = mode;
    state->score = 0;
    state->misses = 0;
    state->player_pos = POS_UPPER_LEFT;
    state->slip_anim_peel = -1;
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

    if (state->slip_anim_peel >= 0) {
        if (now_ms - state->slip_anim_timer > 400)
            state->slip_anim_peel = -1;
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
        if (state->peds[i].state != PED_WALKING)
            continue;

        state->peds[i].step++;

        if (state->peds[i].step >= STEPS_PER_PATH) {
            int target = state->peds[i].peel_target;
            bool covered = ((int)state->player_pos == target);

            if (covered) {
                state->peds[i].state = PED_SAFE;
                if (state->score < MAX_SCORE)
                    state->score++;
            } else {
                state->peds[i].state = PED_SLIPPED;
                state->misses++;
                state->slip_anim_peel = target;
                state->slip_anim_timer = now_ms;
            }
        }
    }

    for (int i = 0; i < MAX_PEDESTRIANS; i++) {
        if (state->peds[i].state == PED_SAFE ||
            state->peds[i].state == PED_SLIPPED)
            state->peds[i].state = PED_INACTIVE;
    }

    if (state->misses >= MAX_MISSES)
        state->mode = MODE_GAME_OVER;

    if (state->score > 0 && state->score % 100 == 0) {
        uint32_t ns = state->spawn_interval_ms - 50;
        if (ns >= 600) state->spawn_interval_ms = ns;
        uint32_t nt = state->tick_interval_ms - 20;
        if (nt >= 200) state->tick_interval_ms = nt;
    }
}

void game_move(GameState *state, PlayerPos pos, uint32_t now_ms) {
    state->player_pos = pos;
    state->last_input_time = now_ms;
}

void game_reset(GameState *state) {
    GameMode prev = state->mode;
    game_init(state);
    state->mode = prev == MODE_GAME_OVER ? MODE_TITLE : prev;
}
