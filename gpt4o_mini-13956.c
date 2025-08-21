//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <alsa/asoundlib.h>

#define SAMPLE_RATE 44100
#define FREQUENCY 440.0
#define DURATION 5.0
#define AMPLITUDE 0.5

void romantic_sound(double frequency, double duration) {
    int size = (int)(SAMPLE_RATE * duration);
    int16_t *buffer = malloc(size * sizeof(int16_t));
    if (!buffer) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    for (int i = 0; i < size; i++) {
        double time = (double)i / SAMPLE_RATE;
        buffer[i] = (int16_t)(AMPLITUDE * 32767 * sin(2 * M_PI * frequency * time));
    }

    // Setup ALSA
    snd_pcm_t *handle;
    snd_pcm_hw_params_t *params;

    if (snd_pcm_open(&handle, "default", SND_PCM_STREAM_PLAYBACK, 0) < 0) {
        fprintf(stderr, "Unable to open PCM device\n");
        free(buffer);
        return;
    }

    snd_pcm_hw_params_alloca(&params);
    snd_pcm_hw_params_any(handle, params);
    snd_pcm_set_params(handle, SND_PCM_FORMAT_S16_LE, 
                       SND_PCM_ACCESS_RW_INTERLEAVED, 
                       1, SAMPLE_RATE, 1, 500000); // 0.5 sec

    // Play the romantic melody
    snd_pcm_writei(handle, buffer, size);
    snd_pcm_drain(handle);
    
    // Clean up
    snd_pcm_close(handle);
    free(buffer);
}

int main() {
    printf("A Romantic Symphony is about to begin...\n");
    romantic_sound(FREQUENCY, DURATION);
    printf("The melody has danced through the air...\n");
    return 0;
}