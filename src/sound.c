#include "sound.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define SAMPLE_RATE 44100
#define AMPLITUDE   4000

int sound_init(SoundCtx *ctx) {
    SDL_AudioSpec want, have;
    memset(&want, 0, sizeof(want));
    want.freq = SAMPLE_RATE;
    want.format = AUDIO_S16SYS;
    want.channels = 1;
    want.samples = 1024;
    want.callback = NULL;

    ctx->device = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
    if (ctx->device == 0)
        return -1;

    ctx->sample_rate = have.freq;
    ctx->initialized = true;
    SDL_PauseAudioDevice(ctx->device, 0);
    return 0;
}

void sound_beep(SoundCtx *ctx, int freq_hz, int duration_ms) {
    if (!ctx->initialized)
        return;

    int num_samples = (ctx->sample_rate * duration_ms) / 1000;
    int16_t *buf = malloc((size_t)num_samples * sizeof(int16_t));
    if (!buf)
        return;

    for (int i = 0; i < num_samples; i++) {
        double t = (double)i / ctx->sample_rate;
        double wave = sin(2.0 * M_PI * freq_hz * t);
        double env = 1.0;
        int fade_samples = num_samples / 10;
        if (i < fade_samples)
            env = (double)i / fade_samples;
        else if (i > num_samples - fade_samples)
            env = (double)(num_samples - i) / fade_samples;
        buf[i] = (int16_t)(wave * AMPLITUDE * env);
    }

    SDL_QueueAudio(ctx->device, buf, (Uint32)(num_samples * sizeof(int16_t)));
    free(buf);
}

void sound_miss(SoundCtx *ctx) {
    sound_beep(ctx, 220, 100);
    sound_beep(ctx, 180, 150);
}

void sound_score(SoundCtx *ctx) {
    sound_beep(ctx, 880, 50);
}

void sound_game_over(SoundCtx *ctx) {
    sound_beep(ctx, 440, 150);
    sound_beep(ctx, 330, 150);
    sound_beep(ctx, 220, 150);
    sound_beep(ctx, 165, 300);
}

void sound_shutdown(SoundCtx *ctx) {
    if (ctx->initialized) {
        SDL_CloseAudioDevice(ctx->device);
        ctx->initialized = false;
    }
}
