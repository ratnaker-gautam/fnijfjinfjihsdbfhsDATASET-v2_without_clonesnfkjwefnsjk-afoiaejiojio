//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <portaudio.h>

#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 256
#define TABLE_SIZE 200

typedef struct {
    float sine[TABLE_SIZE];
    int phase;
} paData;

void initSineWave(paData *data, float frequency) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        data->sine[i] = sinf((float)i * frequency * (M_PI * 2) / SAMPLE_RATE);
    }
    data->phase = 0;
}

int audioCallback(const void *inputBuffer, 
                  void *outputBuffer,
                  unsigned long framesPerBuffer,
                  const PaStreamCallbackTimeInfo *timeInfo,
                  PaStreamCallbackFlags statusFlags,
                  void *userData) {
    paData *data = (paData *)userData;
    float *out = (float *)outputBuffer;
    
    for (unsigned long i = 0; i < framesPerBuffer; i++) {
        *out++ = data->sine[data->phase];  // Left channel
        *out++ = data->sine[data->phase];  // Right channel
        data->phase = (data->phase + 1) % TABLE_SIZE; // Update phase
    }
    return paContinue;
}

void runPostApocalypticSynth() {
    paData data;
    initSineWave(&data, 440.0); // A4 Note

    PaError err;
    err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "PortAudio Error: %s\n", Pa_GetErrorText(err));
        return;
    }

    PaStream *stream;
    err = Pa_OpenDefaultStream(&stream,
                               0,          // No input
                               2,          // Stereo output
                               paFloat32,  // 32-bit floating point output
                               SAMPLE_RATE,
                               FRAMES_PER_BUFFER,
                               audioCallback,
                               &data);
    
    if (err != paNoError) {
        fprintf(stderr, "PortAudio Error: %s\n", Pa_GetErrorText(err));
        return;
    }

    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio Error: %s\n", Pa_GetErrorText(err));
        return;
    }

    printf("Synthesizer: The echoes of a lost civilization. Press Enter to stop...\n");
    getchar(); // Wait for user input

    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio Error: %s\n", Pa_GetErrorText(err));
    }

    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio Error: %s\n", Pa_GetErrorText(err));
    }

    Pa_Terminate();
    printf("The echoes have faded, the silence returns.\n");
}

int main() {
    runPostApocalypticSynth();
    return 0;
}