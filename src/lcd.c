#include "lcd.h"
#include <stdio.h>
#include <string.h>

static const int DIGIT_SEGMENTS[10][7] = {
    {1,1,1,1,1,1,0},
    {0,1,1,0,0,0,0},
    {1,1,0,1,1,0,1},
    {1,1,1,1,0,0,1},
    {0,1,1,0,0,1,1},
    {1,0,1,1,0,1,1},
    {1,0,1,1,1,1,1},
    {1,1,1,0,0,0,0},
    {1,1,1,1,1,1,1},
    {1,1,1,1,0,1,1},
};

static void set_seg_on(SDL_Renderer *r) {
    SDL_SetRenderDrawColor(r, LCD_SEG_ON_R, LCD_SEG_ON_G, LCD_SEG_ON_B, 255);
}

static void set_seg_off(SDL_Renderer *r) {
    SDL_SetRenderDrawColor(r, LCD_SEG_OFF_R, LCD_SEG_OFF_G, LCD_SEG_OFF_B, 255);
}

static void set_bg(SDL_Renderer *r) {
    SDL_SetRenderDrawColor(r, LCD_BG_R, LCD_BG_G, LCD_BG_B, 255);
}

static void fill_rect(SDL_Renderer *r, int x, int y, int w, int h) {
    SDL_Rect rc = {x, y, w, h};
    SDL_RenderFillRect(r, &rc);
}

static void draw_7seg_digit(SDL_Renderer *r, int x, int y, int digit, int sw, int sh) {
    if (digit < 0 || digit > 9) return;
    const int *s = DIGIT_SEGMENTS[digit];
    int g = 2;
    int hw = sw / 2;

    if (s[0]) set_seg_on(r); else set_seg_off(r);
    fill_rect(r, x + g, y, sw - 2*g, sh);

    if (s[1]) set_seg_on(r); else set_seg_off(r);
    fill_rect(r, x + sw - sh, y + g, sh, hw - g);

    if (s[2]) set_seg_on(r); else set_seg_off(r);
    fill_rect(r, x + sw - sh, y + hw + g, sh, hw - g);

    if (s[3]) set_seg_on(r); else set_seg_off(r);
    fill_rect(r, x + g, y + sw - sh, sw - 2*g, sh);

    if (s[4]) set_seg_on(r); else set_seg_off(r);
    fill_rect(r, x, y + hw + g, sh, hw - g);

    if (s[5]) set_seg_on(r); else set_seg_off(r);
    fill_rect(r, x, y + g, sh, hw - g);

    if (s[6]) set_seg_on(r); else set_seg_off(r);
    fill_rect(r, x + g, y + hw - sh/2, sw - 2*g, sh);
}

static void draw_score(SDL_Renderer *r, int x, int y, int score) {
    int d[4];
    d[0] = (score / 1000) % 10;
    d[1] = (score / 100) % 10;
    d[2] = (score / 10) % 10;
    d[3] = score % 10;
    int leading = 1;
    for (int i = 0; i < 4; i++) {
        if (d[i] == 0 && leading && i < 3) {
            set_seg_off(r);
            fill_rect(r, x + i*28, y, 22, 22);
        } else {
            leading = 0;
            draw_7seg_digit(r, x + i*28, y, d[i], 22, 3);
        }
    }
}

static void draw_ambulance_icon(SDL_Renderer *r, int x, int y) {
    set_seg_on(r);
    fill_rect(r, x, y, 16, 8);
    set_bg(r);
    fill_rect(r, x + 5, y + 1, 6, 2);
    fill_rect(r, x + 7, y + 0, 2, 4);
    set_seg_on(r);
    fill_rect(r, x + 1, y + 8, 3, 3);
    fill_rect(r, x + 12, y + 8, 3, 3);
}

static void draw_building_left(SDL_Renderer *r) {
    set_seg_off(r);
    fill_rect(r, 5, 60, 50, 180);
    fill_rect(r, 5, 50, 30, 10);
    set_bg(r);
    fill_rect(r, 12, 75, 10, 12);
    fill_rect(r, 32, 75, 10, 12);
    fill_rect(r, 12, 100, 10, 12);
    fill_rect(r, 32, 100, 10, 12);
    fill_rect(r, 18, 195, 18, 45);
    set_seg_off(r);
    fill_rect(r, 55, 120, 30, 4);
    fill_rect(r, 55, 185, 30, 4);
}

static void draw_tree_right(SDL_Renderer *r) {
    set_seg_off(r);
    fill_rect(r, 355, 180, 6, 60);
    int cx = 358, cy = 140;
    for (int dy = -30; dy <= 30; dy += 2) {
        int hw = 25 - (dy < 0 ? -dy : dy) * 25 / 35;
        if (hw > 0)
            fill_rect(r, cx - hw, cy + dy, hw * 2, 2);
    }
}

static void draw_street(SDL_Renderer *r) {
    set_seg_off(r);
    fill_rect(r, 55, 122, LCD_WIDTH - 110, 3);
    fill_rect(r, 55, 187, LCD_WIDTH - 110, 3);
    fill_rect(r, 55, 240, LCD_WIDTH - 110, 3);

    for (int x = 70; x < LCD_WIDTH - 70; x += 16) {
        fill_rect(r, x, 155, 8, 2);
        fill_rect(r, x, 215, 8, 2);
    }
}

static void draw_banana_peel(SDL_Renderer *r, int x, int y) {
    set_seg_on(r);
    fill_rect(r, x, y + 4, 14, 4);
    fill_rect(r, x + 2, y, 3, 4);
    fill_rect(r, x + 9, y, 3, 4);
    fill_rect(r, x + 5, y - 2, 4, 3);
}

static void draw_person_walking(SDL_Renderer *r, int x, int y) {
    set_seg_on(r);
    fill_rect(r, x + 3, y, 6, 6);
    fill_rect(r, x + 4, y + 6, 4, 10);
    fill_rect(r, x, y + 8, 4, 3);
    fill_rect(r, x + 8, y + 8, 4, 3);
    fill_rect(r, x + 2, y + 16, 3, 6);
    fill_rect(r, x + 7, y + 16, 3, 6);
}

static void draw_person_slipped(SDL_Renderer *r, int x, int y) {
    set_seg_on(r);
    fill_rect(r, x, y + 10, 18, 4);
    fill_rect(r, x + 6, y + 6, 6, 6);
    fill_rect(r, x - 2, y + 2, 4, 8);
    fill_rect(r, x + 16, y + 2, 4, 8);
    fill_rect(r, x + 2, y + 14, 6, 3);
    fill_rect(r, x + 10, y + 14, 6, 3);
}

static void draw_player_char(SDL_Renderer *r, int x, int y) {
    set_seg_on(r);
    fill_rect(r, x + 4, y, 8, 8);
    fill_rect(r, x + 5, y + 8, 6, 14);
    fill_rect(r, x, y + 10, 5, 4);
    fill_rect(r, x + 11, y + 10, 5, 4);
    fill_rect(r, x + 3, y + 22, 4, 8);
    fill_rect(r, x + 9, y + 22, 4, 8);
    fill_rect(r, x - 4, y + 6, 8, 3);
    fill_rect(r, x + 12, y + 6, 8, 3);
}

static const uint8_t FONT_5X7[][5] = {
    {0x7C,0x12,0x12,0x12,0x7C},
    {0x7E,0x4A,0x4A,0x4A,0x34},
    {0x3C,0x42,0x42,0x42,0x24},
    {0x7E,0x42,0x42,0x42,0x3C},
    {0x7E,0x4A,0x4A,0x4A,0x42},
    {0x7E,0x0A,0x0A,0x0A,0x02},
    {0x3C,0x42,0x52,0x52,0x34},
    {0x7E,0x08,0x08,0x08,0x7E},
    {0x00,0x42,0x7E,0x42,0x00},
    {0x20,0x40,0x40,0x40,0x3E},
    {0x7E,0x08,0x14,0x22,0x40},
    {0x7E,0x40,0x40,0x40,0x40},
    {0x7E,0x04,0x08,0x04,0x7E},
    {0x7E,0x04,0x08,0x10,0x7E},
    {0x3C,0x42,0x42,0x42,0x3C},
    {0x7E,0x12,0x12,0x12,0x0C},
    {0x3C,0x42,0x52,0x22,0x5C},
    {0x7E,0x12,0x32,0x52,0x0C},
    {0x24,0x4A,0x4A,0x4A,0x30},
    {0x02,0x02,0x7E,0x02,0x02},
    {0x3E,0x40,0x40,0x40,0x3E},
    {0x1E,0x20,0x40,0x20,0x1E},
    {0x3E,0x40,0x30,0x40,0x3E},
    {0x42,0x24,0x18,0x24,0x42},
    {0x06,0x08,0x70,0x08,0x06},
    {0x62,0x52,0x4A,0x46,0x42},
};
static const uint8_t DIGIT_FONT[][5] = {
    {0x3C,0x42,0x42,0x42,0x3C},
    {0x00,0x44,0x7E,0x40,0x00},
    {0x64,0x52,0x52,0x52,0x4C},
    {0x22,0x42,0x4A,0x4A,0x36},
    {0x18,0x14,0x12,0x7E,0x10},
    {0x2E,0x4A,0x4A,0x4A,0x32},
    {0x3C,0x4A,0x4A,0x4A,0x30},
    {0x02,0x02,0x62,0x12,0x0E},
    {0x34,0x4A,0x4A,0x4A,0x34},
    {0x0C,0x52,0x52,0x52,0x3C},
};
static const uint8_t COLON_FONT[5] = {0x00,0x24,0x00,0x24,0x00};

static void draw_text(SDL_Renderer *r, int x, int y, const char *text, int scale) {
    set_seg_on(r);
    int cx = x;
    for (const char *p = text; *p; p++) {
        const uint8_t *glyph = NULL;
        if (*p >= 'A' && *p <= 'Z')
            glyph = FONT_5X7[*p - 'A'];
        else if (*p >= 'a' && *p <= 'z')
            glyph = FONT_5X7[*p - 'a'];
        else if (*p >= '0' && *p <= '9')
            glyph = DIGIT_FONT[*p - '0'];
        else if (*p == ':')
            glyph = COLON_FONT;
        else {
            cx += 6 * scale;
            continue;
        }
        for (int col = 0; col < 5; col++) {
            for (int row = 0; row < 7; row++) {
                if (glyph[col] & (1 << row)) {
                    fill_rect(r, cx + col * scale, y + row * scale, scale, scale);
                }
            }
        }
        cx += 6 * scale;
    }
}

int lcd_init(LcdDisplay *lcd) {
    lcd->window = SDL_CreateWindow(
        "VTech Time & Fun - Banana (1981)",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        LCD_WIDTH * WINDOW_SCALE, LCD_HEIGHT * WINDOW_SCALE,
        SDL_WINDOW_SHOWN
    );
    if (!lcd->window) return -1;

    lcd->renderer = SDL_CreateRenderer(lcd->window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!lcd->renderer) {
        SDL_DestroyWindow(lcd->window);
        return -1;
    }

    SDL_RenderSetLogicalSize(lcd->renderer, LCD_WIDTH, LCD_HEIGHT);
    return 0;
}

static void draw_game_bg(SDL_Renderer *r) {
    draw_building_left(r);
    draw_tree_right(r);
    draw_street(r);
    draw_banana_peel(r, 120, 225);
    draw_banana_peel(r, 265, 225);
}

static int ped_x(const Pedestrian *p) {
    int base_x;
    bool left_side = (p->path == 0 || p->path == 2);
    if (left_side) {
        if (p->from_left)
            base_x = 60 + p->step * 25;
        else
            base_x = 170 - p->step * 25;
    } else {
        if (p->from_left)
            base_x = 220 + p->step * 25;
        else
            base_x = 330 - p->step * 25;
    }
    return base_x;
}

static int ped_y(const Pedestrian *p) {
    if (p->path < 2)
        return 128;
    return 193;
}

void lcd_render(LcdDisplay *lcd, const GameState *state) {
    SDL_Renderer *r = lcd->renderer;
    set_bg(r);
    SDL_RenderClear(r);

    draw_game_bg(r);

    if (state->mode == MODE_GAME_A)
        draw_text(r, 70, 8, "GAME A", 2);
    else if (state->mode == MODE_GAME_B)
        draw_text(r, 70, 8, "GAME B", 2);

    draw_score(r, LCD_WIDTH - 120, 8, state->score);

    for (int i = 0; i < state->misses && i < MAX_MISSES; i++) {
        draw_ambulance_icon(r, LCD_WIDTH - 25, 40 + i * 16);
    }

    for (int i = 0; i < MAX_PEDESTRIANS; i++) {
        if (state->peds[i].state != PED_WALKING)
            continue;
        int px = ped_x(&state->peds[i]);
        int py = ped_y(&state->peds[i]);
        draw_person_walking(r, px, py);
    }

    if (state->slip_anim_path >= 0) {
        int sx = (state->slip_anim_path == 0 || state->slip_anim_path == 2) ? 115 : 260;
        int sy = state->slip_anim_path < 2 ? 126 : 191;
        draw_person_slipped(r, sx, sy);
    }

    int player_x = (state->player_pos == POS_LEFT) ? 110 : 255;
    int player_y = 200;
    draw_player_char(r, player_x, player_y);

    SDL_RenderPresent(r);
}

void lcd_render_title(LcdDisplay *lcd) {
    SDL_Renderer *r = lcd->renderer;
    set_bg(r);
    SDL_RenderClear(r);

    draw_text(r, 100, 40, "VTECH", 4);
    draw_text(r, 60, 100, "TIME AND FUN", 3);
    draw_text(r, 120, 160, "BANANA", 3);

    set_seg_off(r);
    fill_rect(r, 80, 210, 240, 2);

    draw_text(r, 80, 225, "1 GAME A  2 GAME B", 2);
    draw_text(r, 100, 255, "T TIME  Q QUIT", 2);

    SDL_RenderPresent(r);
}

void lcd_render_game_over(LcdDisplay *lcd, int score) {
    SDL_Renderer *r = lcd->renderer;
    set_bg(r);
    SDL_RenderClear(r);

    draw_text(r, 100, 60, "GAME OVER", 3);

    for (int i = 0; i < MAX_MISSES; i++) {
        draw_ambulance_icon(r, 130 + i * 24, 110);
    }

    draw_text(r, 150, 150, "SCORE", 3);
    draw_score(r, 150, 190, score);
    draw_text(r, 80, 240, "1 GAME A  2 GAME B", 2);

    SDL_RenderPresent(r);
}

void lcd_render_clock(LcdDisplay *lcd, int hours, int minutes, int seconds) {
    SDL_Renderer *r = lcd->renderer;
    set_bg(r);
    SDL_RenderClear(r);

    draw_building_left(r);
    draw_tree_right(r);

    char buf[16];
    snprintf(buf, sizeof(buf), "%02d:%02d:%02d", hours, minutes, seconds);
    draw_text(r, 110, 30, buf, 3);

    draw_text(r, 140, 90, "TIME", 2);

    set_seg_off(r);
    fill_rect(r, 60, 120, 280, 2);

    draw_text(r, 80, 260, "1 GAME A  2 GAME B", 2);

    SDL_RenderPresent(r);
}

void lcd_shutdown(LcdDisplay *lcd) {
    if (lcd->renderer) SDL_DestroyRenderer(lcd->renderer);
    if (lcd->window) SDL_DestroyWindow(lcd->window);
    lcd->renderer = NULL;
    lcd->window = NULL;
}
