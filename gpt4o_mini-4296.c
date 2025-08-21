//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <alsa/asoundlib.h>

#define SAMPLE_RATE 44100
#define FREQUENCY 440.0  // A4 note
#define DURATION 5.0      // seconds
#define AMPLITUDE 32767   // Max amplitude for int16_t

void generate_sine_wave(int16_t *buffer, size_t length, int frequency, int amplitude, int sample_rate) {
    for (size_t i = 0; i < length; i++) {
        buffer[i] = (int16_t)(amplitude * sin((2 * M_PI * frequency * i) / sample_rate));
    }
}

int main() {
    snd_pcm_t *pcm_handle;
    snd_pcm_hw_params_t *params;
    int pcm;
    unsigned int rate = SAMPLE_RATE;
    int channels = 1; // Mono
    int buffer_size = SAMPLE_RATE * DURATION;
    int16_t *buffer = (int16_t *)malloc(buffer_size * sizeof(int16_t));

    if (!buffer) {
        perror("Unable to allocate buffer");
        exit(EXIT_FAILURE);
    }

    generate_sine_wave(buffer, buffer_size, FREQUENCY, AMPLITUDE, SAMPLE_RATE);

    // Open PCM device for playback
    pcm = snd_pcm_open(&pcm_handle, "default", SND_PCM_STREAM_PLAYBACK, 0);
    if (pcm < 0) {
        fprintf(stderr, "snd_pcm_open failed: %s\n", snd_strerror(pcm));
        free(buffer);
        exit(EXIT_FAILURE);
    }

    // Allocate parameters and set values
    snd_pcm_hw_params_malloc(&params);
    snd_pcm_hw_params_any(pcm_handle, params);
    snd_pcm_hw_params_set_access(pcm_handle, params, SND_PCM_ACCESS_RW_INTERLEAVED);
    snd_pcm_hw_params_set_format(pcm_handle, params, SND_PCM_FORMAT_S16_LE);
    snd_pcm_hw_params_set_rate_near(pcm_handle, params, &rate, 0);
    snd_pcm_hw_params_set_channels(pcm_handle, params, channels);

    // Write the parameters to the PCM device
    pcm = snd_pcm_hw_params(pcm_handle, params);
    if (pcm < 0) {
        fprintf(stderr, "snd_pcm_hw_params failed: %s\n", snd_strerror(pcm));
        snd_pcm_close(pcm_handle);
        free(buffer);
        exit(EXIT_FAILURE);
    }

    // Prepare the device for playback
    snd_pcm_prepare(pcm_handle);

    // Play the generated buffer
    pcm = snd_pcm_writei(pcm_handle, buffer, buffer_size);
    if (pcm < 0) {
        fprintf(stderr, "snd_pcm_writei failed: %s\n", snd_strerror(pcm));
        snd_pcm_close(pcm_handle);
        free(buffer);
        exit(EXIT_FAILURE);
    }

    // Clean up
    snd_pcm_drain(pcm_handle);
    snd_pcm_close(pcm_handle);
    free(buffer);

    printf("Finished playing sine wave at %.2f Hz for %.2f seconds.\n", FREQUENCY, DURATION);
    return 0;
}