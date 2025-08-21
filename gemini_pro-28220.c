//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <portaudio.h>

#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 512
#define NUM_CHANNELS 2

typedef struct {
    float gain;
    float pan;
} ChannelSettings;

typedef struct {
    ChannelSettings channels[NUM_CHANNELS];
} MixerSettings;

typedef struct {
    float* buffer;
    int num_samples;
} AudioBuffer;

AudioBuffer* create_audio_buffer(int num_samples) {
    AudioBuffer* buffer = malloc(sizeof(AudioBuffer));
    buffer->buffer = malloc(num_samples * sizeof(float));
    buffer->num_samples = num_samples;
    return buffer;
}

void destroy_audio_buffer(AudioBuffer* buffer) {
    free(buffer->buffer);
    free(buffer);
}

ChannelSettings default_channel_settings() {
    ChannelSettings settings;
    settings.gain = 1.0f;
    settings.pan = 0.0f;
    return settings;
}

MixerSettings default_mixer_settings() {
    MixerSettings settings;
    for (int i = 0; i < NUM_CHANNELS; i++) {
        settings.channels[i] = default_channel_settings();
    }
    return settings;
}

void mix_audio(MixerSettings* mixer_settings, AudioBuffer* input_buffers[], AudioBuffer* output_buffer) {
    for (int i = 0; i < output_buffer->num_samples; i++) {
        float left = 0.0f;
        float right = 0.0f;
        for (int j = 0; j < NUM_CHANNELS; j++) {
            ChannelSettings* channel_settings = &mixer_settings->channels[j];
            float gain = channel_settings->gain;
            float pan = channel_settings->pan;
            float sample = input_buffers[j]->buffer[i];
            left += gain * sample * (1.0f - pan);
            right += gain * sample * pan;
        }
        output_buffer->buffer[i * 2] = left;
        output_buffer->buffer[i * 2 + 1] = right;
    }
}

void audio_callback(void* user_data, float** input_buffers, float** output_buffers, int num_frames) {
    MixerSettings* mixer_settings = (MixerSettings*)user_data;
    AudioBuffer input_buffers_wrapped[NUM_CHANNELS];
    for (int i = 0; i < NUM_CHANNELS; i++) {
        input_buffers_wrapped[i].buffer = input_buffers[i];
        input_buffers_wrapped[i].num_samples = num_frames;
    }
    AudioBuffer output_buffer;
    output_buffer.buffer = output_buffers[0];
    output_buffer.num_samples = num_frames;
    mix_audio(mixer_settings, input_buffers_wrapped, &output_buffer);
}

int main() {
    PaStream* stream;
    PaError err;

    MixerSettings mixer_settings = default_mixer_settings();

    err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return 1;
    }

    err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, NUM_CHANNELS, paFloat32, SAMPLE_RATE, FRAMES_PER_BUFFER, audio_callback, &mixer_settings);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return 1;
    }

    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return 1;
    }

    while (1) {
        // Process audio...
    }

    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return 1;
    }

    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return 1;
    }

    Pa_Terminate();

    return 0;
}