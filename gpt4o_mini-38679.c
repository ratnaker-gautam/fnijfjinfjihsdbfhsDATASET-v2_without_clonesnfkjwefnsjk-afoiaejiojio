//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <alsa/asoundlib.h>
#include <math.h>
#include <unistd.h>

#define PCM_DEVICE "default"
#define SAMPLE_RATE 44100
#define NUM_SECONDS 5
#define FREQUENCY 440.0  // Frequency for A4 note
#define SAMPLE_SIZE 2    // 16-bit audio

void play_sine_wave(double frequency, int duration) {
    snd_pcm_t *handle;
    snd_pcm_hw_params_t *params;
    unsigned int rate = SAMPLE_RATE;
    int dir;
    int frames;
    int size;
    double amplitude = 0.5; // Amplitude of the sine wave
    int16_t *buffer;

    // Allocate the buffer for one second of audio
    size = SAMPLE_RATE * SAMPLE_SIZE * duration;
    buffer = (int16_t *) malloc(size);
    if (!buffer) {
        fprintf(stderr, "Failed to allocate memory for audio buffer\n");
        exit(EXIT_FAILURE);
    }

    // Generate the sine wave samples
    for (int i = 0; i < size / SAMPLE_SIZE; ++i) {
        buffer[i] = (int16_t) (amplitude * 32767 * sin(2.0 * M_PI * frequency * i / SAMPLE_RATE));
    }

    // Open PCM device for playback
    if (snd_pcm_open(&handle, PCM_DEVICE, SND_PCM_STREAM_PLAYBACK, 0) < 0) {
        fprintf(stderr, "Unable to open PCM device\n");
        free(buffer);
        exit(EXIT_FAILURE);
    }

    // Allocate hardware parameters object
    snd_pcm_hw_params_alloca(&params);
    snd_pcm_hw_params_any(handle, params);
    
    // Set the desired hardware parameters
    snd_pcm_hw_params_set_rate_near(handle, params, &rate, &dir);
    snd_pcm_hw_params_set_format(handle, params, SND_PCM_FORMAT_S16_LE);
    snd_pcm_hw_params_set_channels(handle, params, 1);
    snd_pcm_hw_params(handle, params);
    
    // Prepare the device for playback
    snd_pcm_prepare(handle);

    // Write audio data to the PCM device
    while (1) {
        frames = snd_pcm_writei(handle, buffer, size / SAMPLE_SIZE);
        if (frames < 0) {
            frames = snd_pcm_recover(handle, frames, 0);
        }
        if (frames < 0) {
            fprintf(stderr, "Error writing to PCM device: %s\n", snd_strerror(frames));
            break;
        }
    }

    snd_pcm_drain(handle);
    snd_pcm_close(handle);
    free(buffer);
}

int main() {
    printf("🎶 Welcome to the Sine Wave Audio Generator! 🎶\n");
    printf("Generating a sine wave at %.2f Hz for %d seconds...\n", FREQUENCY, NUM_SECONDS);
    
    play_sine_wave(FREQUENCY, NUM_SECONDS);

    printf("🎉 Finished playing the sine wave! 🎉\n");
    return 0;
}