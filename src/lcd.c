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

static void draw_awning(SDL_Renderer *r) {
    set_seg_off(r);
    fill_rect(r, 10, 45, 80, 8);
    for (int i = 0; i < 8; i++) {
        int xp = 10 + i * 10;
        if (i % 2 == 0) set_seg_on(r); else set_seg_off(r);
        fill_rect(r, xp, 53, 10, 6);
    }
    set_seg_off(r);
    fill_rect(r, 10, 59, 80, 2);
}

static void draw_fountain(SDL_Renderer *r) {
    set_seg_off(r);
    fill_rect(r, 310, 55, 30, 20);
    fill_rect(r, 315, 48, 20, 7);
    fill_rect(r, 322, 42, 6, 6);
    int cx = 325, cy = 35;
    for (int i = 0; i < 7; i++) {
        int dx = (i - 3) * 4;
        int dy = -(7 - (i < 3 ? i : 6 - i) * 2);
        fill_rect(r, cx + dx, cy + dy, 2, 2);
    }
}

static void draw_car(SDL_Renderer *r) {
    set_seg_off(r);
    fill_rect(r, 5, 200, 45, 25);
    fill_rect(r, 12, 190, 30, 12);
    set_bg(r);
    fill_rect(r, 15, 193, 10, 7);
    fill_rect(r, 30, 193, 10, 7);
    set_seg_off(r);
    fill_rect(r, 10, 225, 8, 8);
    fill_rect(r, 35, 225, 8, 8);
}

static void draw_hydrant(SDL_Renderer *r) {
    set_seg_off(r);
    fill_rect(r, 358, 210, 12, 22);
    fill_rect(r, 354, 215, 20, 5);
    fill_rect(r, 360, 205, 8, 5);
}

static void draw_pave_upper(SDL_Renderer *r) {
    set_seg_off(r);
    fill_rect(r, 10, 62, LCD_WIDTH - 20, 2);
    fill_rect(r, 10, 105, LCD_WIDTH - 20, 2);
}

static void draw_pave_middle(SDL_Renderer *r) {
    set_seg_off(r);
    fill_rect(r, 10, 130, LCD_WIDTH - 20, 2);
    fill_rect(r, 10, 170, LCD_WIDTH - 20, 2);
}

static void draw_pave_lower(SDL_Renderer *r) {
    set_seg_off(r);
    fill_rect(r, 55, 175, LCD_WIDTH - 110, 2);
    fill_rect(r, 55, 240, LCD_WIDTH - 110, 2);
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 5; col++) {
            int xp = 60 + col * 56;
            int yp = 180 + row * 20;
            set_seg_off(r);
            fill_rect(r, xp, yp, 50, 18);
            set_bg(r);
            fill_rect(r, xp + 1, yp + 1, 48, 16);
        }
    }
}

static void draw_peel_marker(SDL_Renderer *r, int x, int y) {
    set_seg_on(r);
    fill_rect(r, x, y, 2, 8);
    fill_rect(r, x + 6, y, 2, 8);
    fill_rect(r, x - 1, y + 3, 10, 2);
    fill_rect(r, x + 1, y + 1, 2, 2);
    fill_rect(r, x + 5, y + 1, 2, 2);
    fill_rect(r, x + 1, y + 5, 2, 2);
    fill_rect(r, x + 5, y + 5, 2, 2);
}

static const int PEEL_X[NUM_PEELS] = {100, 280, 100, 280};
static const int PEEL_Y[NUM_PEELS] = {90, 90, 220, 220};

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

static void draw_worker(SDL_Renderer *r, int x, int y, bool reaching_up) {
    set_seg_on(r);
    fill_rect(r, x + 4, y + 2, 8, 8);
    fill_rect(r, x + 5, y + 10, 6, 12);
    fill_rect(r, x + 3, y + 22, 4, 7);
    fill_rect(r, x + 9, y + 22, 4, 7);
    if (reaching_up) {
        fill_rect(r, x, y + 10, 5, 3);
        fill_rect(r, x + 11, y + 10, 5, 3);
        fill_rect(r, x - 2, y, 4, 12);
        fill_rect(r, x + 14, y, 4, 12);
    } else {
        fill_rect(r, x, y + 12, 5, 3);
        fill_rect(r, x + 11, y + 12, 5, 3);
        fill_rect(r, x - 2, y + 12, 4, 12);
        fill_rect(r, x + 14, y + 12, 4, 12);
    }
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
    draw_awning(r);
    draw_fountain(r);
    draw_car(r);
    draw_hydrant(r);
    draw_pave_upper(r);
    draw_pave_middle(r);
    draw_pave_lower(r);
    for (int i = 0; i < NUM_PEELS; i++)
        draw_peel_marker(r, PEEL_X[i], PEEL_Y[i]);
}

static int ped_x(const Pedestrian *p) {
    int target = p->peel_target;
    bool left_col = (target == POS_UPPER_LEFT || target == POS_LOWER_LEFT);
    int dest_x = left_col ? 100 : 280;
    if (p->from_left) {
        int start = left_col ? 20 : 190;
        return start + (dest_x - start) * p->step / STEPS_PER_PATH;
    } else {
        int start = left_col ? 180 : 370;
        return start + (dest_x - start) * p->step / STEPS_PER_PATH;
    }
}

static int ped_y(const Pedestrian *p) {
    int target = p->peel_target;
    return (target == POS_UPPER_LEFT || target == POS_UPPER_RIGHT) ? 72 : 195;
}

static const int WORKER_X[NUM_PEELS] = {95, 275, 95, 275};

void lcd_render(LcdDisplay *lcd, const GameState *state) {
    SDL_Renderer *r = lcd->renderer;
    set_bg(r);
    SDL_RenderClear(r);

    draw_game_bg(r);

    if (state->mode == MODE_GAME_A)
        draw_text(r, 10, 8, "GAME A", 2);
    else if (state->mode == MODE_GAME_B)
        draw_text(r, 10, 8, "GAME B", 2);

    draw_score(r, 160, 8, state->score);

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

    if (state->slip_anim_peel >= 0) {
        int sp = state->slip_anim_peel;
        draw_person_slipped(r, PEEL_X[sp] - 4, PEEL_Y[sp] - 6);
    }

    int pp = (int)state->player_pos;
    bool reaching_up = (pp == POS_UPPER_LEFT || pp == POS_UPPER_RIGHT);
    int wx = WORKER_X[pp];
    int wy = 132;
    draw_worker(r, wx, wy, reaching_up);

    SDL_RenderPresent(r);
}

void lcd_render_title(LcdDisplay *lcd) {
    SDL_Renderer *r = lcd->renderer;
    set_bg(r);
    SDL_RenderClear(r);

    draw_text(r, 100, 40, "VTECH", 4);
    draw_text(r, 50, 100, "TIME AND FUN", 3);
    draw_text(r, 120, 155, "BANANA", 3);
    set_seg_off(r);
    fill_rect(r, 80, 205, 240, 2);
    draw_text(r, 55, 220, "1 GAME A  2 GAME B", 2);
    draw_text(r, 75, 250, "T TIME  ESC QUIT", 2);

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
    draw_text(r, 55, 245, "1 GAME A  2 GAME B", 2);

    SDL_RenderPresent(r);
}

void lcd_render_clock(LcdDisplay *lcd, int hours, int minutes, int seconds) {
    SDL_Renderer *r = lcd->renderer;
    set_bg(r);
    SDL_RenderClear(r);

    draw_awning(r);
    draw_fountain(r);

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
