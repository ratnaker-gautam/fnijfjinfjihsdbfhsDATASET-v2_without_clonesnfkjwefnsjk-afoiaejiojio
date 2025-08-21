//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <alsa/asoundlib.h>

#define SAMPLE_RATE 44100
#define CHANNELS 1
#define BUFFER_SIZE 1024

void error_exit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    snd_pcm_t *capture_handle, *playback_handle;
    snd_pcm_hw_params_t *hw_params;
    int err;
    float gain = 2.0; // Gain factor to amplify the audio

    // Initialize ALSA capture
    if ((err = snd_pcm_open(&capture_handle, "default", SND_PCM_STREAM_CAPTURE, 0)) < 0) {
        error_exit("Unable to open capture device");
    }

    if ((err = snd_pcm_hw_params_malloc(&hw_params)) < 0) {
        error_exit("Unable to allocate hardware parameter structure");
    }

    if ((err = snd_pcm_hw_params_any(capture_handle, hw_params)) < 0) {
        error_exit("Unable to initialize hardware parameter structure");
    }

    if ((err = snd_pcm_set_params(capture_handle, SND_PCM_FORMAT_S16_LE, SND_PCM_ACCESS_RW_INTERLEAVED, CHANNELS, SAMPLE_RATE, 1, 500000)) < 0) {
        error_exit("Unable to set PCM parameters");
    }

    // Initialize ALSA playback
    if ((err = snd_pcm_open(&playback_handle, "default", SND_PCM_STREAM_PLAYBACK, 0)) < 0) {
        error_exit("Unable to open playback device");
    }

    if ((err = snd_pcm_hw_params_malloc(&hw_params)) < 0) {
        error_exit("Unable to allocate hardware parameter structure");
    }

    if ((err = snd_pcm_hw_params_any(playback_handle, hw_params)) < 0) {
        error_exit("Unable to initialize hardware parameter structure");
    }

    if ((err = snd_pcm_set_params(playback_handle, SND_PCM_FORMAT_S16_LE, SND_PCM_ACCESS_RW_INTERLEAVED, CHANNELS, SAMPLE_RATE, 1, 500000)) < 0) {
        error_exit("Unable to set PCM parameters");
    }

    // Create a buffer for audio data
    int16_t buffer[BUFFER_SIZE];

    printf("Starting audio processing...\n");

    while (1) {
        // Capture audio
        int frames = snd_pcm_readi(capture_handle, buffer, BUFFER_SIZE);
        if (frames < 0) {
            frames = snd_pcm_recover(capture_handle, frames, 0);
        }

        // Apply gain
        for (int i = 0; i < frames; i++) {
            int32_t sample = buffer[i] * gain;
            // clamp to int16_t range
            if (sample > 32767) {
                sample = 32767;
            } else if (sample < -32768) {
                sample = -32768;
            }
            buffer[i] = (int16_t)sample;
        }

        // Play audio
        if ((frames = snd_pcm_writei(playback_handle, buffer, frames)) < 0) {
            frames = snd_pcm_recover(playback_handle, frames, 0);
        }
    }

    // Clean up
    snd_pcm_drain(playback_handle);
    snd_pcm_close(playback_handle);
    snd_pcm_drain(capture_handle);
    snd_pcm_close(capture_handle);
    snd_pcm_hw_params_free(hw_params);
    
    printf("Audio processing finished.\n");
    return 0;
}