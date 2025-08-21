//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <alsa/asoundlib.h>

#define SAMPLE_RATE 44100
#define DURATION 5 // Duration of the sound in seconds
#define FREQUENCY 440 // Frequency of the sine wave (A4)
#define AMPLITUDE 32767 // Maximum amplitude for 16-bit signed samples

void generate_sine_wave(int16_t *buffer, int size, double frequency, int amplitude, int sample_rate) {
    for (int i = 0; i < size; i++) {
        buffer[i] = (int16_t)(amplitude * sin(2 * M_PI * frequency * ((double)i / sample_rate)));
    }
}

void play_audio(int16_t *buffer, int size) {
    snd_pcm_t *handle;
    snd_pcm_hw_params_t *params;
    int rc;

    // Open PCM device for playback
    if ((rc = snd_pcm_open(&handle, "default", SND_PCM_STREAM_PLAYBACK, 0)) < 0) {
        fprintf(stderr, "Unable to open pcm device: %s\n", snd_strerror(rc));
        exit(EXIT_FAILURE);
    }

    // Allocate parameters object
    snd_pcm_hw_params_alloca(&params);
    snd_pcm_hw_params_any(handle, params);
    
    // Set the desired access type
    snd_pcm_hw_params_set_access(handle, params, SND_PCM_ACCESS_RW_INTERLEAVED);

    // Set the sample format
    snd_pcm_hw_params_set_format(handle, params, SND_PCM_FORMAT_S16_LE);

    // Set the sample rate
    unsigned int rate = SAMPLE_RATE;
    snd_pcm_hw_params_set_rate_near(handle, params, &rate, 0);

    // Set the number of channels
    snd_pcm_hw_params_set_channels(handle, params, 1);

    // Apply the hardware parameters to the PCM device
    if ((rc = snd_pcm_hw_params(handle, params)) < 0) {
        fprintf(stderr, "Unable to set hw parameters: %s\n", snd_strerror(rc));
        exit(EXIT_FAILURE);
    }

    // Play the audio data
    snd_pcm_prepare(handle);
    snd_pcm_writei(handle, buffer, size);
    
    // Clean up and close
    snd_pcm_drain(handle);
    snd_pcm_close(handle);
}

int main() {
    int num_samples = SAMPLE_RATE * DURATION;
    int16_t *buffer = (int16_t *)malloc(num_samples * sizeof(int16_t));
    
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    // Generate a sine wave
    generate_sine_wave(buffer, num_samples, FREQUENCY, AMPLITUDE, SAMPLE_RATE);

    // Play the generated sine wave
    play_audio(buffer, num_samples);

    // Free the allocated memory
    free(buffer);
    return EXIT_SUCCESS;
}