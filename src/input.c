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
            case SDLK_q:
            case SDLK_KP_7:
                return BTN_UPPER_LEFT;
            case SDLK_w:
            case SDLK_KP_9:
                return BTN_UPPER_RIGHT;
            case SDLK_a:
            case SDLK_KP_1:
                return BTN_LOWER_LEFT;
            case SDLK_s:
            case SDLK_KP_3:
                return BTN_LOWER_RIGHT;
            case SDLK_1:
                return BTN_GAME_A;
            case SDLK_2:
                return BTN_GAME_B;
            case SDLK_t:
                return BTN_TIME;
            case SDLK_m:
                return BTN_ALARM;
            case SDLK_ESCAPE:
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
