//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <portaudio.h>

#define NUM_CHANNELS 2
#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 1024

// Function to handle audio input
static int audioCallback( const void *inputBuffer, void *outputBuffer,
                           unsigned long framesPerBuffer,
                           const PaStreamCallbackTimeInfo* timeInfo,
                           PaStreamCallbackFlags statusFlags,
                           void *userData )
{
    float *in = (float*)inputBuffer;
    float *out = (float*)outputBuffer;

    for (int i = 0; i < framesPerBuffer; i++)
    {
        // Apply a simple echo effect
        out[i * NUM_CHANNELS] = in[i * NUM_CHANNELS] * 0.5f + out[i * NUM_CHANNELS - FRAMES_PER_BUFFER];
        out[i * NUM_CHANNELS + 1] = in[i * NUM_CHANNELS + 1] * 0.5f + out[i * NUM_CHANNELS + 1 - FRAMES_PER_BUFFER];
    }

    return paContinue;
}

int main(void)
{
    // Initialize PortAudio
    PaError err = Pa_Initialize();
    if (err != paNoError)
    {
        fprintf(stderr, "Error initializing PortAudio: %s\n", Pa_GetErrorText(err));
        return EXIT_FAILURE;
    }

    // Open an audio stream for playback and recording
    PaStream *stream;
    err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, NUM_CHANNELS, paFloat32, SAMPLE_RATE, FRAMES_PER_BUFFER, audioCallback, NULL);
    if (err != paNoError)
    {
        fprintf(stderr, "Error opening audio stream: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return EXIT_FAILURE;
    }

    // Start the audio stream
    err = Pa_StartStream(stream);
    if (err != paNoError)
    {
        fprintf(stderr, "Error starting audio stream: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return EXIT_FAILURE;
    }

    // Wait for the user to press Enter
    printf("Press Enter to quit.\n");
    getchar();

    // Stop the audio stream
    err = Pa_StopStream(stream);
    if (err != paNoError)
    {
        fprintf(stderr, "Error stopping audio stream: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return EXIT_FAILURE;
    }

    // Close the audio stream
    err = Pa_CloseStream(stream);
    if (err != paNoError)
    {
        fprintf(stderr, "Error closing audio stream: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return EXIT_FAILURE;
    }

    // Terminate PortAudio
    Pa_Terminate();

    return EXIT_SUCCESS;
}