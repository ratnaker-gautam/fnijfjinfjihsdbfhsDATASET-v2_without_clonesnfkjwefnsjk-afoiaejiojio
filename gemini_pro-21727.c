//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: secure
#include <stdlib.h>
#include <stdio.h>
#include <portaudio.h>

#define SAMPLE_RATE  (44100)
#define NUM_CHANNELS (2)
#define NUM_SECONDS  (5)
#define FRAMES_PER_BUFFER (64)

typedef struct {
    float *data;
    int num_frames;
    int current_frame;
} AudioBuffer;

AudioBuffer *init_buffer(int num_frames) {
    AudioBuffer *buffer = (AudioBuffer *)malloc(sizeof(AudioBuffer));
    if (!buffer) {
        return NULL;
    }

    buffer->data = (float *)malloc(num_frames * sizeof(float));
    if (!buffer->data) {
        free(buffer);
        return NULL;
    }

    buffer->num_frames = num_frames;
    buffer->current_frame = 0;

    return buffer;
}

void free_buffer(AudioBuffer *buffer) {
    if (buffer) {
        if (buffer->data) {
            free(buffer->data);
        }
        free(buffer);
    }
}

int record_audio(AudioBuffer *buffer) {
    int i;
    float *data = buffer->data;

    PaError err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "Error initializing PortAudio: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    PaStream *stream;
    err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, 0, paFloat32, SAMPLE_RATE, FRAMES_PER_BUFFER, NULL, NULL);
    if (err != paNoError) {
        fprintf(stderr, "Error opening default stream: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return -1;
    }

    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error starting stream: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return -1;
    }

    while (buffer->current_frame < buffer->num_frames) {
        err = Pa_ReadStream(stream, data, FRAMES_PER_BUFFER);
        if (err != paNoError) {
            fprintf(stderr, "Error reading stream: %s\n", Pa_GetErrorText(err));
            Pa_StopStream(stream);
            Pa_CloseStream(stream);
            Pa_Terminate();
            return -1;
        }

        data += FRAMES_PER_BUFFER;
        buffer->current_frame += FRAMES_PER_BUFFER;
    }

    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error stopping stream: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return -1;
    }

    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error closing stream: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return -1;
    }

    Pa_Terminate();

    return 0;
}

int play_audio(AudioBuffer *buffer) {
    int i;
    float *data = buffer->data;

    PaError err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "Error initializing PortAudio: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    PaStream *stream;
    err = Pa_OpenDefaultStream(&stream, 0, NUM_CHANNELS, paFloat32, SAMPLE_RATE, FRAMES_PER_BUFFER, NULL, NULL);
    if (err != paNoError) {
        fprintf(stderr, "Error opening default stream: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return -1;
    }

    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error starting stream: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return -1;
    }

    while (buffer->current_frame < buffer->num_frames) {
        err = Pa_WriteStream(stream, data, FRAMES_PER_BUFFER);
        if (err != paNoError) {
            fprintf(stderr, "Error writing stream: %s\n", Pa_GetErrorText(err));
            Pa_StopStream(stream);
            Pa_CloseStream(stream);
            Pa_Terminate();
            return -1;
        }

        data += FRAMES_PER_BUFFER;
        buffer->current_frame += FRAMES_PER_BUFFER;
    }

    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error stopping stream: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return -1;
    }

    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error closing stream: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return -1;
    }

    Pa_Terminate();

    return 0;
}

int main() {
    AudioBuffer *buffer = init_buffer(NUM_SECONDS * SAMPLE_RATE);
    if (!buffer) {
        fprintf(stderr, "Error initializing buffer\n");
        return -1;
    }

    int err = record_audio(buffer);
    if (err != 0) {
        fprintf(stderr, "Error recording audio\n");
        free_buffer(buffer);
        return -1;
    }

    err = play_audio(buffer);
    if (err != 0) {
        fprintf(stderr, "Error playing audio\n");
        free_buffer(buffer);
        return -1;
    }

    free_buffer(buffer);

    return 0;
}