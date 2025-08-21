//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <portaudio.h>

#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 256
#define AMPLITUDE 0.5
#define DISTORTION_LEVEL 1.5

typedef struct {
    float left_phase;
    float right_phase;
} paTestData;

static int audioCallback(const void *inputBuffer, 
                         void *outputBuffer, 
                         unsigned long framesPerBuffer,
                         const PaStreamCallbackTimeInfo *timeInfo,
                         PaStreamCallbackFlags statusFlags,
                         void *userData) {
    float *in = (float*)inputBuffer;
    float *out = (float*)outputBuffer;
    paTestData *data = (paTestData*)userData;
    unsigned int i;

    // Processing the audio
    for (i = 0; i < framesPerBuffer; i++) {
        // Simple Distortion Effect
        float inputSample = (*in++); // Read audio input
        
        // Apply distortion
        float distortedSample = inputSample * DISTORTION_LEVEL;
        if (distortedSample > 1.0) distortedSample = 1.0;
        if (distortedSample < -1.0) distortedSample = -1.0;

        *out++ = distortedSample * AMPLITUDE; // Output left
        *out++ = distortedSample * AMPLITUDE; // Output right
    }
    return paContinue;
}

int main(void) {
    PaError err;
    paTestData data;

    // Initialize PortAudio
    err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return EXIT_FAILURE;
    }

    PaStream *stream;
    
    // Open audio stream
    err = Pa_OpenDefaultStream(&stream,
                               2,          // Input channels
                               2,          // Output channels
                               paFloat32,  // 32 bit floating point output
                               SAMPLE_RATE,
                               FRAMES_PER_BUFFER,
                               audioCallback,
                               &data);
    
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return EXIT_FAILURE;
    }

    // Start the stream
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return EXIT_FAILURE;
    }

    printf("Hit ENTER to stop the program...\n");
    getchar(); // Wait for user to press Enter

    // Stop the stream
    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
    }

    // Close the stream
    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
    }

    // Terminate PortAudio
    Pa_Terminate();
    
    printf("Finished. Goodbye!\n");
    return EXIT_SUCCESS;
}