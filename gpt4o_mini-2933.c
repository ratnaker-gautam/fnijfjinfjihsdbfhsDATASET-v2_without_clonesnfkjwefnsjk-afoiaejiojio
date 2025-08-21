//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_audio.h>

#define MAX_GAIN 2.0

void audio_callback(void* userdata, Uint8* stream, int len) {
    // Cast userdata to the correct type
    float* gain = (float*)userdata;

    // Process audio data
    int16_t* samples = (int16_t*)stream;
    int num_samples = len / sizeof(int16_t);
    
    for (int i = 0; i < num_samples; i++) {
        // Apply gain and clamp to avoid overflow
        int32_t sample = samples[i] * (*gain);
        if (sample > INT16_MAX) {
            sample = INT16_MAX;
        } else if (sample < INT16_MIN) {
            sample = INT16_MIN;
        }
        samples[i] = sample; // Write the processed sample back
    }
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.wav> <gain>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char* input_file = argv[1];
    float gain = atof(argv[2]);

    if (gain < 0.0 || gain > MAX_GAIN) {
        fprintf(stderr, "Gain value must be between 0.0 and %.1f\n", MAX_GAIN);
        return EXIT_FAILURE;
    }

    // SDL initialization
    if (SDL_Init(SDL_INIT_AUDIO) < 0) {
        fprintf(stderr, "Couldn't initialize SDL: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    // Load the WAV file
    SDL_AudioSpec wav_spec;
    Uint8* wav_buffer;
    Uint32 wav_length;

    if (SDL_LoadWAV(input_file, &wav_spec, &wav_buffer, &wav_length) == NULL) {
        fprintf(stderr, "Couldn't load WAV file: %s\n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    // Set the audio callback
    wav_spec.callback = audio_callback;
    wav_spec.userdata = &gain;

    // Open audio device
    if (SDL_OpenAudio(&wav_spec, NULL) < 0) {
        fprintf(stderr, "Couldn't open audio device: %s\n", SDL_GetError());
        SDL_FreeWAV(wav_buffer);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    // Convert to mono if needed
    if (wav_spec.channels != 1) {
        // Allocate mono buffer
        int num_samples = wav_length / (wav_spec.channels * sizeof(int16_t));
        int16_t* mono_buffer = (int16_t*)malloc(num_samples * sizeof(int16_t));
        if (mono_buffer == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            SDL_FreeWAV(wav_buffer);
            SDL_Quit();
            return EXIT_FAILURE;
        }

        // Convert to mono by averaging channels
        for (int i = 0; i < num_samples; i++) {
            int16_t* samples = (int16_t*)(wav_buffer + i * sizeof(int16_t) * wav_spec.channels);
            mono_buffer[i] = (samples[0] + samples[1]) / 2; // Average the two channels
        }

        // Free original buffer and replace with mono buffer
        free(wav_buffer);
        wav_buffer = (Uint8*)mono_buffer;
        wav_length = num_samples * sizeof(int16_t);
        wav_spec.channels = 1; // Update the channel count
    }

    // Start playing audio
    SDL_PauseAudio(0);

    // Wait for audio to finish
    while (wav_length > 0) {
        SDL_Delay(100); // Wait 100 ms before checking buffer
    }

    // Cleanup
    SDL_CloseAudio();
    SDL_FreeWAV(wav_buffer);
    SDL_Quit();

    return EXIT_SUCCESS;
}