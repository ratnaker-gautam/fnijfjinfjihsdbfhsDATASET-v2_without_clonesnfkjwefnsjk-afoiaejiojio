//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <alsa/asoundlib.h>

#define SAMPLE_RATE 44100 // Sample rate in Hz
#define DURATION 5         // Duration of the sound in seconds
#define WAVE_FREQUENCY 440 // Frequency of the wave (A4 note)

void generate_sine_wave(float *buffer, int size, float frequency) {
    for (int i = 0; i < size; i++) {
        buffer[i] = 0.5f * sinf(2 * M_PI * frequency * ((float)i / SAMPLE_RATE)); // Amplitude scaled down
    }
}

void play_sound(float *buffer, int size) {
    snd_pcm_t *handle;
    snd_pcm_hw_params_t *params;
    unsigned int exact_rate = SAMPLE_RATE;

    // Open the ALSA playback device
    if (snd_pcm_open(&handle, "default", SND_PCM_STREAM_PLAYBACK, 0) < 0) {
        perror("Unable to open playback device");
        exit(1);
    }

    // Allocate and initialize hardware parameters
    snd_pcm_hw_params_alloca(&params);
    snd_pcm_hw_params_any(handle, params);
    snd_pcm_hw_params_set_access(handle, params, SND_PCM_ACCESS_RW_INTERLEAVED);
    snd_pcm_hw_params_set_format(handle, params, SND_PCM_FORMAT_FLOAT_LE);
    snd_pcm_hw_params_set_rate_near(handle, params, &exact_rate, 0);
    snd_pcm_hw_params_set_channels(handle, params, 1); // Mono
    snd_pcm_hw_params(handle, params);

    // Prepare the device for playback
    snd_pcm_prepare(handle);

    // Write the buffer to the audio device
    snd_pcm_writei(handle, buffer, size / sizeof(float));

    // Clean up
    snd_pcm_drain(handle);
    snd_pcm_close(handle);
}

int main() {
    int buffer_size = SAMPLE_RATE * DURATION;
    float *buffer = (float *)malloc(buffer_size * sizeof(float));

    if (buffer == NULL) {
        perror("Unable to allocate memory for audio buffer");
        return 1;
    }

    printf("Generating a %.2f Hz sine wave for %d seconds...\n", WAVE_FREQUENCY, DURATION);
    generate_sine_wave(buffer, buffer_size, WAVE_FREQUENCY);
    printf("Generated the sine wave! Now playing it...\n");

    play_sound(buffer, buffer_size * sizeof(float));

    printf("Playback finished! Enjoy the sound!\n");

    free(buffer);
    return 0;
}