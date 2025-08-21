//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <portaudio.h>

// Define the sample rate and number of channels
const int SAMPLE_RATE = 44100;
const int NUM_CHANNELS = 1;

// Define the callback function that will be called by PortAudio to process audio
int callback(const void *inputBuffer, void *outputBuffer,
            unsigned long framesPerBuffer,
            const PaStreamCallbackTimeInfo* timeInfo,
            PaStreamCallbackFlags statusFlags,
            void *userData)
{
    // Cast the input and output buffers to float pointers
    float *in = (float *)inputBuffer;
    float *out = (float *)outputBuffer;

    // Apply a simple echo effect
    for (int i = 0; i < framesPerBuffer; i++) {
        out[i] = in[i] + 0.5 * in[i-1];
    }

    return paContinue;
}

int main()
{
    // Initialize PortAudio
    PaError err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "Error initializing PortAudio: %s\n", Pa_GetErrorText(err));
        return 1;
    }

    // Open the default audio input and output devices
    PaStream *stream;
    err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, NUM_CHANNELS, paFloat32, SAMPLE_RATE,
                                paFramesPerBufferUnspecified, callback, NULL);
    if (err != paNoError) {
        fprintf(stderr, "Error opening audio stream: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return 1;
    }

    // Start the audio stream
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error starting audio stream: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return 1;
    }

    // Wait for the user to press Enter to stop the stream
    printf("Press Enter to stop the stream.\n");
    getchar();

    // Stop the audio stream
    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error stopping audio stream: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return 1;
    }

    // Close the audio stream
    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error closing audio stream: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return 1;
    }

    // Terminate PortAudio
    Pa_Terminate();

    return 0;
}