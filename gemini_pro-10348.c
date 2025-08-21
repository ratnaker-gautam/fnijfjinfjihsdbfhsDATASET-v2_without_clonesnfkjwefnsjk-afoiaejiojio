//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <portaudio.h>
#include <stdbool.h>
#include <math.h>

// Define the sample rate and number of channels
#define SAMPLE_RATE 44100
#define NUM_CHANNELS 2

// Define the block size
#define BLOCK_SIZE 1024

// Define the number of seconds to record
#define NUM_SECONDS 5

// Create a sine wave generator function
float sine_wave(float frequency, float amplitude, float time) {
    return amplitude * sin(2 * M_PI * frequency * time);
}

// Create a callback function that will be called by PortAudio to process audio data
int callback(const void *inputBuffer, void *outputBuffer,
             unsigned long framesPerBuffer,
             const PaStreamCallbackTimeInfo* timeInfo,
             PaStreamCallbackFlags statusFlags,
             void *userData) {
    // Get the current time
    float time = timeInfo->outputBufferDacTime;

    // Generate the sine wave
    float sine_value = sine_wave(440, 0.5, time);

    // Copy the sine wave to the output buffer
    float *out = (float *)outputBuffer;
    for (int i = 0; i < framesPerBuffer * NUM_CHANNELS; i++) {
        *out++ = sine_value;
    }

    return paContinue;
}

int main() {
    // Initialize PortAudio
    PaError err = Pa_Initialize();
    if (err != paNoError) {
        printf("Error initializing PortAudio: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    // Open a stream for playback
    PaStream *stream;
    err = Pa_OpenDefaultStream(&stream, 0, NUM_CHANNELS, paFloat32, SAMPLE_RATE, BLOCK_SIZE, callback, NULL);
    if (err != paNoError) {
        printf("Error opening stream: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return -1;
    }

    // Start the stream
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        printf("Error starting stream: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return -1;
    }

    // Sleep for a few seconds to allow the stream to run
    Pa_Sleep(1000 * NUM_SECONDS);

    // Stop the stream
    err = Pa_StopStream(stream);
    if (err != paNoError) {
        printf("Error stopping stream: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return -1;
    }

    // Close the stream
    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        printf("Error closing stream: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return -1;
    }

    // Terminate PortAudio
    Pa_Terminate();

    return 0;
}