#ifndef SOUND_H
#define SOUND_H

#include <stdbool.h>
#include <SDL.h>

typedef struct {
    SDL_AudioDeviceID device;
    int               sample_rate;
    bool              initialized;
} SoundCtx;

int  sound_init(SoundCtx *ctx);
void sound_beep(SoundCtx *ctx, int freq_hz, int duration_ms);
void sound_miss(SoundCtx *ctx);
void sound_score(SoundCtx *ctx);
void sound_game_over(SoundCtx *ctx);
void sound_shutdown(SoundCtx *ctx);

#endif
