#ifndef INPUT_H
#define INPUT_H

#include <SDL.h>
#include <stdbool.h>

typedef enum {
    BTN_NONE,
    BTN_UPPER_LEFT,
    BTN_UPPER_RIGHT,
    BTN_LOWER_LEFT,
    BTN_LOWER_RIGHT,
    BTN_GAME_A,
    BTN_GAME_B,
    BTN_TIME,
    BTN_ALARM,
    BTN_QUIT
} ButtonInput;

ButtonInput input_poll(void);
bool        input_is_quit(void);

#endif
