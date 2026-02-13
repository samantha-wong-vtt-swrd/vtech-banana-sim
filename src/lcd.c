#include "lcd.h"
#include <stdio.h>
#include <string.h>

static const int DIGIT_SEGMENTS[10][7] = {
    {1,1,1,1,1,1,0}, /* 0 */
    {0,1,1,0,0,0,0}, /* 1 */
    {1,1,0,1,1,0,1}, /* 2 */
    {1,1,1,1,0,0,1}, /* 3 */
    {0,1,1,0,0,1,1}, /* 4 */
    {1,0,1,1,0,1,1}, /* 5 */
    {1,0,1,1,1,1,1}, /* 6 */
    {1,1,1,0,0,0,0}, /* 7 */
    {1,1,1,1,1,1,1}, /* 8 */
    {1,1,1,1,0,1,1}, /* 9 */
};

static void draw_segment_h(SDL_Renderer *r, int x, int y, int w, int h, int on) {
    if (on) {
        SDL_SetRenderDrawColor(r, LCD_SEG_ON_R, LCD_SEG_ON_G, LCD_SEG_ON_B, 255);
    } else {
        SDL_SetRenderDrawColor(r, LCD_SEG_OFF_R, LCD_SEG_OFF_G, LCD_SEG_OFF_B, 255);
    }
    SDL_Rect rect = {x, y, w, h};
    SDL_RenderFillRect(r, &rect);
}

static void draw_7seg_digit(SDL_Renderer *r, int x, int y, int digit, int seg_w, int seg_h) {
    if (digit < 0 || digit > 9)
        return;
    const int *s = DIGIT_SEGMENTS[digit];
    int gap = 2;

    draw_segment_h(r, x + gap, y, seg_w - 2 * gap, seg_h, s[0]);
    draw_segment_h(r, x + seg_w - seg_h, y + gap, seg_h, (seg_w - seg_h) / 2 - gap, s[1]);
    draw_segment_h(r, x + seg_w - seg_h, y + seg_w / 2 + gap, seg_h, (seg_w - seg_h) / 2 - gap, s[2]);
    draw_segment_h(r, x + gap, y + seg_w - seg_h, seg_w - 2 * gap, seg_h, s[3]);
    draw_segment_h(r, x, y + seg_w / 2 + gap, seg_h, (seg_w - seg_h) / 2 - gap, s[4]);
    draw_segment_h(r, x, y + gap, seg_h, (seg_w - seg_h) / 2 - gap, s[5]);
    draw_segment_h(r, x + gap, y + (seg_w - seg_h) / 2, seg_w - 2 * gap, seg_h, s[6]);
}

static void draw_score(SDL_Renderer *r, int x, int y, int score) {
    int digits[4];
    digits[0] = (score / 1000) % 10;
    digits[1] = (score / 100) % 10;
    digits[2] = (score / 10) % 10;
    digits[3] = score % 10;

    for (int i = 0; i < 4; i++) {
        draw_7seg_digit(r, x + i * 32, y, digits[i], 24, 4);
    }
}

static void draw_ambulance(SDL_Renderer *r, int x, int y, int count) {
    for (int i = 0; i < count && i < MAX_MISSES; i++) {
        SDL_SetRenderDrawColor(r, LCD_SEG_ON_R, LCD_SEG_ON_G, LCD_SEG_ON_B, 255);
        SDL_Rect body = {x + i * 22, y, 18, 10};
        SDL_RenderFillRect(r, &body);
        SDL_Rect cross_h = {x + i * 22 + 6, y + 2, 6, 2};
        SDL_Rect cross_v = {x + i * 22 + 8, y + 1, 2, 4};
        SDL_SetRenderDrawColor(r, LCD_BG_R, LCD_BG_G, LCD_BG_B, 255);
        SDL_RenderFillRect(r, &cross_h);
        SDL_RenderFillRect(r, &cross_v);
        SDL_SetRenderDrawColor(r, LCD_SEG_ON_R, LCD_SEG_ON_G, LCD_SEG_ON_B, 255);
        SDL_Rect wh1 = {x + i * 22 + 2, y + 10, 4, 4};
        SDL_Rect wh2 = {x + i * 22 + 12, y + 10, 4, 4};
        SDL_RenderFillRect(r, &wh1);
        SDL_RenderFillRect(r, &wh2);
    }
}

static void draw_player(SDL_Renderer *r, PlayerPos pos) {
    int x = (pos == POS_LEFT) ? 100 : 260;
    int y = 180;

    SDL_SetRenderDrawColor(r, LCD_SEG_ON_R, LCD_SEG_ON_G, LCD_SEG_ON_B, 255);
    SDL_Rect head = {x + 8, y - 16, 12, 12};
    SDL_RenderFillRect(r, &head);
    SDL_Rect body_r = {x + 10, y - 4, 8, 20};
    SDL_RenderFillRect(r, &body_r);
    SDL_Rect arm_l = {x, y, 10, 4};
    SDL_RenderFillRect(r, &arm_l);
    SDL_Rect arm_r = {x + 18, y, 10, 4};
    SDL_RenderFillRect(r, &arm_r);
    SDL_Rect leg_l = {x + 8, y + 16, 4, 12};
    SDL_RenderFillRect(r, &leg_l);
    SDL_Rect leg_r = {x + 16, y + 16, 4, 12};
    SDL_RenderFillRect(r, &leg_r);
}

static void draw_banana_peel(SDL_Renderer *r, int x, int y, bool active) {
    if (!active) return;

    SDL_SetRenderDrawColor(r, LCD_SEG_ON_R, LCD_SEG_ON_G, LCD_SEG_ON_B, 255);
    SDL_Rect peel = {x, y, 16, 6};
    SDL_RenderFillRect(r, &peel);
    SDL_Rect stem = {x + 6, y - 4, 4, 4};
    SDL_RenderFillRect(r, &stem);
}

static void draw_pedestrian_sprite(SDL_Renderer *r, int x, int y) {
    SDL_SetRenderDrawColor(r, LCD_SEG_ON_R, LCD_SEG_ON_G, LCD_SEG_ON_B, 255);
    SDL_Rect head = {x + 2, y, 8, 8};
    SDL_RenderFillRect(r, &head);
    SDL_Rect body_r = {x + 3, y + 8, 6, 12};
    SDL_RenderFillRect(r, &body_r);
    SDL_Rect leg1 = {x + 1, y + 20, 4, 6};
    SDL_RenderFillRect(r, &leg1);
    SDL_Rect leg2 = {x + 7, y + 20, 4, 6};
    SDL_RenderFillRect(r, &leg2);
}

static void draw_lane_lines(SDL_Renderer *r) {
    SDL_SetRenderDrawColor(r, LCD_SEG_OFF_R, LCD_SEG_OFF_G, LCD_SEG_OFF_B, 255);

    for (int i = 0; i < NUM_LANES + 1; i++) {
        int y = 130 + i * 30;
        for (int x = 20; x < LCD_WIDTH - 20; x += 12) {
            SDL_Rect dash = {x, y, 8, 2};
            SDL_RenderFillRect(r, &dash);
        }
    }
}

static void draw_pedestrians(SDL_Renderer *r, const GameState *state) {
    for (int i = 0; i < MAX_PEDESTRIANS; i++) {
        if (!state->pedestrians[i].occupied)
            continue;

        int lane = state->pedestrians[i].lane;
        int prog = state->pedestrians[i].progress;
        int base_x = 40 + prog * 60;
        int base_y = 135 + lane * 30;

        if (base_x > LCD_WIDTH - 40)
            base_x = LCD_WIDTH - 40;

        draw_pedestrian_sprite(r, base_x, base_y);
    }
}

static void draw_text_simple(SDL_Renderer *r, int x, int y, const char *text, int scale) {
    static const uint8_t FONT_5X7[][5] = {
        {0x7C,0x12,0x12,0x12,0x7C}, /* A */
        {0x7E,0x4A,0x4A,0x4A,0x34}, /* B */
        {0x3C,0x42,0x42,0x42,0x24}, /* C */
        {0x7E,0x42,0x42,0x42,0x3C}, /* D */
        {0x7E,0x4A,0x4A,0x4A,0x42}, /* E */
        {0x7E,0x0A,0x0A,0x0A,0x02}, /* F */
        {0x3C,0x42,0x52,0x52,0x34}, /* G */
        {0x7E,0x08,0x08,0x08,0x7E}, /* H */
        {0x00,0x42,0x7E,0x42,0x00}, /* I */
        {0x20,0x40,0x40,0x40,0x3E}, /* J */
        {0x7E,0x08,0x14,0x22,0x40}, /* K */
        {0x7E,0x40,0x40,0x40,0x40}, /* L */
        {0x7E,0x04,0x08,0x04,0x7E}, /* M */
        {0x7E,0x04,0x08,0x10,0x7E}, /* N */
        {0x3C,0x42,0x42,0x42,0x3C}, /* O */
        {0x7E,0x12,0x12,0x12,0x0C}, /* P */
        {0x3C,0x42,0x52,0x22,0x5C}, /* Q */
        {0x7E,0x12,0x32,0x52,0x0C}, /* R */
        {0x24,0x4A,0x4A,0x4A,0x30}, /* S */
        {0x02,0x02,0x7E,0x02,0x02}, /* T */
        {0x3E,0x40,0x40,0x40,0x3E}, /* U */
        {0x1E,0x20,0x40,0x20,0x1E}, /* V */
        {0x3E,0x40,0x30,0x40,0x3E}, /* W */
        {0x42,0x24,0x18,0x24,0x42}, /* X */
        {0x06,0x08,0x70,0x08,0x06}, /* Y */
        {0x62,0x52,0x4A,0x46,0x42}, /* Z */
    };
    static const uint8_t DIGIT_FONT[][5] = {
        {0x3C,0x42,0x42,0x42,0x3C}, /* 0 */
        {0x00,0x44,0x7E,0x40,0x00}, /* 1 */
        {0x64,0x52,0x52,0x52,0x4C}, /* 2 */
        {0x22,0x42,0x4A,0x4A,0x36}, /* 3 */
        {0x18,0x14,0x12,0x7E,0x10}, /* 4 */
        {0x2E,0x4A,0x4A,0x4A,0x32}, /* 5 */
        {0x3C,0x4A,0x4A,0x4A,0x30}, /* 6 */
        {0x02,0x02,0x62,0x12,0x0E}, /* 7 */
        {0x34,0x4A,0x4A,0x4A,0x34}, /* 8 */
        {0x0C,0x52,0x52,0x52,0x3C}, /* 9 */
    };
    static const uint8_t SPACE_FONT[5] = {0,0,0,0,0};
    static const uint8_t COLON_FONT[5] = {0x00,0x24,0x00,0x24,0x00};
    static const uint8_t DASH_FONT[5]  = {0x08,0x08,0x08,0x08,0x08};
    static const uint8_t BANG_FONT[5]  = {0x00,0x00,0x5E,0x00,0x00};

    SDL_SetRenderDrawColor(r, LCD_SEG_ON_R, LCD_SEG_ON_G, LCD_SEG_ON_B, 255);

    int cx = x;
    for (const char *p = text; *p; p++) {
        const uint8_t *glyph = SPACE_FONT;
        if (*p >= 'A' && *p <= 'Z')
            glyph = FONT_5X7[*p - 'A'];
        else if (*p >= 'a' && *p <= 'z')
            glyph = FONT_5X7[*p - 'a'];
        else if (*p >= '0' && *p <= '9')
            glyph = DIGIT_FONT[*p - '0'];
        else if (*p == ':')
            glyph = COLON_FONT;
        else if (*p == '-')
            glyph = DASH_FONT;
        else if (*p == '!')
            glyph = BANG_FONT;

        for (int col = 0; col < 5; col++) {
            for (int row = 0; row < 7; row++) {
                if (glyph[col] & (1 << row)) {
                    SDL_Rect px = {cx + col * scale, y + row * scale, scale, scale};
                    SDL_RenderFillRect(r, &px);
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
    if (!lcd->window)
        return -1;

    lcd->renderer = SDL_CreateRenderer(lcd->window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!lcd->renderer) {
        SDL_DestroyWindow(lcd->window);
        return -1;
    }

    SDL_RenderSetLogicalSize(lcd->renderer, LCD_WIDTH, LCD_HEIGHT);
    return 0;
}

void lcd_render(LcdDisplay *lcd, const GameState *state) {
    SDL_SetRenderDrawColor(lcd->renderer, LCD_BG_R, LCD_BG_G, LCD_BG_B, 255);
    SDL_RenderClear(lcd->renderer);

    draw_score(lcd->renderer, LCD_WIDTH - 140, 10, state->score);
    draw_ambulance(lcd->renderer, 10, 10, state->misses);
    draw_lane_lines(lcd->renderer);
    draw_banana_peel(lcd->renderer, 120, 195, state->peel_left);
    draw_banana_peel(lcd->renderer, 260, 195, state->peel_right);
    draw_player(lcd->renderer, state->player_pos);
    draw_pedestrians(lcd->renderer, state);

    if (state->mode == MODE_GAME_A)
        draw_text_simple(lcd->renderer, 10, 40, "GAME A", 2);
    else if (state->mode == MODE_GAME_B)
        draw_text_simple(lcd->renderer, 10, 40, "GAME B", 2);

    SDL_RenderPresent(lcd->renderer);
}

void lcd_render_title(LcdDisplay *lcd) {
    SDL_SetRenderDrawColor(lcd->renderer, LCD_BG_R, LCD_BG_G, LCD_BG_B, 255);
    SDL_RenderClear(lcd->renderer);

    draw_text_simple(lcd->renderer, 80, 60, "VTECH", 4);
    draw_text_simple(lcd->renderer, 50, 120, "TIME AND FUN", 3);
    draw_text_simple(lcd->renderer, 120, 170, "BANANA", 3);
    draw_text_simple(lcd->renderer, 60, 230, "A-GAME  B-GAME  T-TIME", 1);

    SDL_RenderPresent(lcd->renderer);
}

void lcd_render_game_over(LcdDisplay *lcd, int score) {
    SDL_SetRenderDrawColor(lcd->renderer, LCD_BG_R, LCD_BG_G, LCD_BG_B, 255);
    SDL_RenderClear(lcd->renderer);

    draw_text_simple(lcd->renderer, 100, 80, "GAME OVER", 3);
    draw_text_simple(lcd->renderer, 120, 140, "SCORE", 3);
    draw_score(lcd->renderer, 145, 190, score);
    draw_text_simple(lcd->renderer, 80, 250, "PRESS A OR B TO PLAY", 1);

    SDL_RenderPresent(lcd->renderer);
}

void lcd_render_clock(LcdDisplay *lcd, int hours, int minutes, int seconds) {
    SDL_SetRenderDrawColor(lcd->renderer, LCD_BG_R, LCD_BG_G, LCD_BG_B, 255);
    SDL_RenderClear(lcd->renderer);

    char buf[16];
    snprintf(buf, sizeof(buf), "%02d:%02d:%02d", hours, minutes, seconds);
    draw_text_simple(lcd->renderer, 100, 120, buf, 4);
    draw_text_simple(lcd->renderer, 80, 250, "PRESS A OR B TO PLAY", 1);

    SDL_RenderPresent(lcd->renderer);
}

void lcd_shutdown(LcdDisplay *lcd) {
    if (lcd->renderer)
        SDL_DestroyRenderer(lcd->renderer);
    if (lcd->window)
        SDL_DestroyWindow(lcd->window);
}
