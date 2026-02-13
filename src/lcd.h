#ifndef LCD_H
#define LCD_H

#include <SDL.h>
#include "game.h"

#define LCD_WIDTH   400
#define LCD_HEIGHT  300
#define WINDOW_SCALE 2

#define LCD_BG_R    0xC5
#define LCD_BG_G    0xCB
#define LCD_BG_B    0x8E

#define LCD_SEG_ON_R  0x1A
#define LCD_SEG_ON_G  0x1A
#define LCD_SEG_ON_B  0x1A

#define LCD_SEG_OFF_R 0xB8
#define LCD_SEG_OFF_G 0xBE
#define LCD_SEG_OFF_B 0x84

typedef struct {
    SDL_Window   *window;
    SDL_Renderer *renderer;
} LcdDisplay;

int  lcd_init(LcdDisplay *lcd);
void lcd_render(LcdDisplay *lcd, const GameState *state);
void lcd_render_title(LcdDisplay *lcd);
void lcd_render_game_over(LcdDisplay *lcd, int score);
void lcd_render_clock(LcdDisplay *lcd, int hours, int minutes, int seconds);
void lcd_shutdown(LcdDisplay *lcd);

#endif
