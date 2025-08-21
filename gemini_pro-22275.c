//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <portaudio.h>

#define NUM_CHANNELS 2
#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 1024

// Callback function for PortAudio.
static int callback(const void *inputBuffer, void *outputBuffer,
                    unsigned long framesPerBuffer,
                    const PaStreamCallbackTimeInfo* timeInfo,
                    PaStreamCallbackFlags statusFlags,
                    void *userData) {
    // Cast input and output buffers to float arrays.
    float *in = (float *)inputBuffer;
    float *out = (float *)outputBuffer;

    // Process the audio data.
    for (int i = 0; i < framesPerBuffer; i++) {
        // Get the input samples for the left and right channels.
        float left = *in++;
        float right = *in++;

        // Apply a simple delay effect to the left channel.
        out[i] = left * 0.5f + out[i - 1] * 0.5f;
        // Copy the right channel to the output buffer.
        out[i + FRAMES_PER_BUFFER] = right;
    }

    return paContinue;
}

int main(int argc, char *argv[]) {
    // Initialize PortAudio.
    PaError err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return EXIT_FAILURE;
    }

    // Open an audio stream for recording and playback.
    PaStream *stream;
    err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, NUM_CHANNELS, paFloat32, SAMPLE_RATE, FRAMES_PER_BUFFER, callback, NULL);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return EXIT_FAILURE;
    }

    // Start the stream.
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return EXIT_FAILURE;
    }

    // Wait for the user to press Enter to stop the stream.
    printf("Press Enter to stop the stream.\n\n");
    getchar();

    // Stop the stream.
    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return EXIT_FAILURE;
    }

    // Close the stream.
    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return EXIT_FAILURE;
    }

    // Terminate PortAudio.
    Pa_Terminate();

    return EXIT_SUCCESS;
}