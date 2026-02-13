#ifndef INPUT_H
#define INPUT_H

#include <SDL.h>
#include <stdbool.h>

typedef enum {
    BTN_NONE,
    BTN_LEFT,
    BTN_RIGHT,
    BTN_GAME_A,
    BTN_GAME_B,
    BTN_TIME,
    BTN_ALARM,
    BTN_QUIT
} ButtonInput;

ButtonInput input_poll(void);
bool        input_is_quit(void);

#endif
