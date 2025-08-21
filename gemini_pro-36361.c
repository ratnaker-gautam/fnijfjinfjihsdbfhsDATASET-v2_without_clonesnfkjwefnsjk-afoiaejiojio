//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <portaudio.h>

/* The sample rate used by the audio device. */
const int SAMPLE_RATE = 44100;

/* The number of channels in the audio data. */
const int NUM_CHANNELS = 2;

/* The size of the audio buffer in samples. */
const int BUFFER_SIZE = 1024;

/* The callback function that will be called by the audio device to process the audio data. */
static int callback(const void *inputBuffer, void *outputBuffer, unsigned long framesPerBuffer, const PaStreamCallbackTimeInfo* timeInfo, PaStreamCallbackFlags statusFlags, void *userData) {
    /* Get the input and output buffers as arrays of floats. */
    const float *input = (const float *)inputBuffer;
    float *output = (float *)outputBuffer;

    /* Process the audio data. */
    for (int i = 0; i < framesPerBuffer; i++) {
        /* Get the left and right input samples. */
        float left = input[2*i];
        float right = input[2*i + 1];

        /* Apply some distortion to the input samples. */
        left = left*left;
        right = right*right;

        /* Set the output samples. */
        output[2*i] = left;
        output[2*i + 1] = right;
    }

    return 0;
}

int main() {
    /* Initialize the PortAudio library. */
    PaError err = Pa_Initialize();
    if (err != paNoError) {
        printf("Error initializing PortAudio: %s\n", Pa_GetErrorText(err));
        return EXIT_FAILURE;
    }

    /* Open the default audio input device. */
    PaStream *stream;
    err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, NUM_CHANNELS, paFloat32, SAMPLE_RATE, BUFFER_SIZE, callback, NULL);
    if (err != paNoError) {
        printf("Error opening audio input device: %s\n", Pa_GetErrorText(err));
        goto cleanup;
    }

    /* Start the audio input stream. */
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        printf("Error starting audio input stream: %s\n", Pa_GetErrorText(err));
        goto cleanup;
    }

    /* Wait for the user to press Enter to quit. */
    printf("Press Enter to quit.\n");
    getchar();

    /* Stop the audio input stream. */
    err = Pa_StopStream(stream);
    if (err != paNoError) {
        printf("Error stopping audio input stream: %s\n", Pa_GetErrorText(err));
        goto cleanup;
    }

    /* Close the audio input stream. */
    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        printf("Error closing audio input stream: %s\n", Pa_GetErrorText(err));
        goto cleanup;
    }

cleanup:
    /* Terminate the PortAudio library. */
    Pa_Terminate();
    return EXIT_SUCCESS;
}