#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <SDL.h>
#include "game.h"
#include "lcd.h"
#include "input.h"
#include "sound.h"
#include "clock.h"

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    LcdDisplay lcd;
    if (lcd_init(&lcd) != 0) {
        fprintf(stderr, "lcd_init failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SoundCtx snd;
    if (sound_init(&snd) != 0) {
        fprintf(stderr, "sound_init failed (continuing without audio): %s\n",
                SDL_GetError());
    }

    srand((unsigned)time(NULL));

    GameState game;
    game_init(&game);

    ClockState clk;
    clock_init(&clk);

    int prev_score = 0;
    int prev_misses = 0;

    while (game.running) {
        uint32_t now = SDL_GetTicks();
        ButtonInput btn = input_poll();

        if (input_is_quit()) {
            game.running = false;
            break;
        }

        switch (game.mode) {
        case MODE_TITLE:
            lcd_render_title(&lcd);
            if (btn == BTN_GAME_A) {
                game_start(&game, MODE_GAME_A);
                game.last_input_time = now;
                game.spawn_timer = now;
            } else if (btn == BTN_GAME_B) {
                game_start(&game, MODE_GAME_B);
                game.last_input_time = now;
                game.spawn_timer = now;
            } else if (btn == BTN_TIME) {
                game.mode = MODE_CLOCK;
            }
            break;

        case MODE_GAME_A:
        case MODE_GAME_B:
            if (btn == BTN_UPPER_LEFT)
                game_move(&game, POS_UPPER_LEFT, now);
            else if (btn == BTN_UPPER_RIGHT)
                game_move(&game, POS_UPPER_RIGHT, now);
            else if (btn == BTN_LOWER_LEFT)
                game_move(&game, POS_LOWER_LEFT, now);
            else if (btn == BTN_LOWER_RIGHT)
                game_move(&game, POS_LOWER_RIGHT, now);
            else if (btn == BTN_TIME)
                game.mode = MODE_CLOCK;

            game_update(&game, now);

            if (game.score > prev_score) {
                sound_score(&snd);
                prev_score = game.score;
            }
            if (game.misses > prev_misses) {
                sound_miss(&snd);
                prev_misses = game.misses;
            }

            if (game.mode == MODE_GAME_OVER)
                sound_game_over(&snd);

            lcd_render(&lcd, &game);
            break;

        case MODE_CLOCK:
            clock_update(&clk, now);
            lcd_render_clock(&lcd, clk.hours, clk.minutes, clk.seconds);
            if (btn == BTN_GAME_A) {
                game_start(&game, MODE_GAME_A);
                game.last_input_time = now;
                game.spawn_timer = now;
                prev_score = 0;
                prev_misses = 0;
            } else if (btn == BTN_GAME_B) {
                game_start(&game, MODE_GAME_B);
                game.last_input_time = now;
                game.spawn_timer = now;
                prev_score = 0;
                prev_misses = 0;
            } else if (btn == BTN_ALARM) {
                clock_toggle_alarm(&clk);
            }
            if (clock_alarm_triggered(&clk))
                sound_beep(&snd, 1000, 500);
            break;

        case MODE_GAME_OVER:
            lcd_render_game_over(&lcd, game.score);
            if (btn == BTN_GAME_A) {
                game_start(&game, MODE_GAME_A);
                game.last_input_time = now;
                game.spawn_timer = now;
                prev_score = 0;
                prev_misses = 0;
            } else if (btn == BTN_GAME_B) {
                game_start(&game, MODE_GAME_B);
                game.last_input_time = now;
                game.spawn_timer = now;
                prev_score = 0;
                prev_misses = 0;
            }
            break;
        }

        SDL_Delay(16);
    }

    sound_shutdown(&snd);
    lcd_shutdown(&lcd);
    SDL_Quit();
    return 0;
}
