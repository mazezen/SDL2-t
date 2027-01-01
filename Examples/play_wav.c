#include "SDL_audio.h"
#include "SDL_error.h"
#include "SDL_stdinc.h"
#include "SDL_timer.h"
#include <SDL.h>
#include <stdbool.h>
#include <stdio.h>

int main(int argc, char **argv)
{

    if (SDL_Init(SDL_INIT_AUDIO) < 0) {
        fprintf(stderr, "SDL_Init failed %s\n", SDL_GetError());
        return 1;
    }

    SDL_AudioSpec wav_spec;
    Uint8 *wav_buffer = NULL;
    Uint32 wav_length = 0;

    if (SDL_LoadWAV("Content/preview.wav", &wav_spec, &wav_buffer, &wav_length) == NULL) {
        fprintf(stderr, "Failed to load WAV: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_AudioDeviceID device_id = SDL_OpenAudioDevice(NULL, 0, &wav_spec, NULL, 0);
    if (device_id == 0) {
        fprintf(stderr, "Failed to open audio device: %s\n", SDL_GetError());
        SDL_FreeWAV(wav_buffer);
        SDL_Quit();
        return 1;
    }

    if (SDL_QueueAudio(device_id, wav_buffer, wav_length) < 0) {
        fprintf(stderr, "Failed to queue audio: %s\n", SDL_GetError());
        SDL_CloseAudioDevice(device_id);
        SDL_free(wav_buffer);
        SDL_Quit();
        return 1;
    }

    SDL_PauseAudioDevice(device_id, 0);
    printf("Playing WAV audio...\n");

    while (SDL_GetQueuedAudioSize(device_id) > 0) {
        SDL_Delay(100);
    }

    SDL_CloseAudioDevice(device_id);
    SDL_FreeWAV(wav_buffer);
    SDL_Quit();

    return 0;
}
