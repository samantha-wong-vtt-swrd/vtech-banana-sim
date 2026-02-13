#include "input.h"

static bool quit_requested = false;

ButtonInput input_poll(void) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            quit_requested = true;
            return BTN_QUIT;
        }
        if (event.type == SDL_KEYDOWN) {
            switch (event.key.keysym.sym) {
            case SDLK_LEFT:
            case SDLK_a:
                return BTN_LEFT;
            case SDLK_RIGHT:
            case SDLK_d:
                return BTN_RIGHT;
            case SDLK_1:
                return BTN_GAME_A;
            case SDLK_2:
                return BTN_GAME_B;
            case SDLK_t:
                return BTN_TIME;
            case SDLK_m:
                return BTN_ALARM;
            case SDLK_ESCAPE:
            case SDLK_q:
                quit_requested = true;
                return BTN_QUIT;
            default:
                break;
            }
        }
    }
    return BTN_NONE;
}

bool input_is_quit(void) {
    return quit_requested;
}
