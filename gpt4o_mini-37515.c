//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <portaudio.h>

#define SAMPLE_RATE 44100   // Samples per second
#define FRAMES_PER_BUFFER 256 // Frames per buffer
#define TABLE_SIZE 200 // Size of the sine wave table
#define AMPLITUDE 0.5f // Amplitude of the sine wave

static float sineTable[TABLE_SIZE];

// This function initializes the sine wave table
void initSineTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        sineTable[i] = AMPLITUDE * (float)sin((M_PI * 2.0f * i) / (float)TABLE_SIZE);
    }
}

// This function generates audio samples
static int audioCallback(const void *inputBuffer, 
                         void *outputBuffer, 
                         unsigned long framesPerBuffer, 
                         const PaStreamCallbackTimeInfo *timeInfo,
                         PaStreamCallbackFlags statusFlags,
                         void *userData) {
    float *out = (float*)outputBuffer;
    static int phase = 0;

    for (unsigned long i = 0; i < framesPerBuffer; i++) {
        *out++ = sineTable[phase]; // Left output
        *out++ = sineTable[phase]; // Right output (stereo)
        phase += 1;
        if (phase >= TABLE_SIZE) 
            phase -= TABLE_SIZE; // Wrap around
    }

    return paContinue; // Continue the stream
}

int main(void) {
    PaError err;

    // Initialize the sine wave table
    initSineTable();

    // Initialize PortAudio
    err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "PortAudio Error: %s\n", Pa_GetErrorText(err));
        return EXIT_FAILURE;
    }

    // Open an audio stream
    PaStream *stream;
    err = Pa_OpenDefaultStream(&stream, 0, 2, paFloat32, SAMPLE_RATE, FRAMES_PER_BUFFER, audioCallback, NULL);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio Error: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return EXIT_FAILURE;
    }

    // Start the audio stream
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio Error: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return EXIT_FAILURE;
    }

    printf("Playing a sine wave. Press Enter to stop...\n");
    getchar(); // Wait for user input to stop

    // Stop and close the audio stream
    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio Error: %s\n", Pa_GetErrorText(err));
    }
    
    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "PortAudio Error: %s\n", Pa_GetErrorText(err));
    }

    // Terminate PortAudio
    Pa_Terminate();
    printf("Finished. Goodbye!\n");
    return EXIT_SUCCESS;
}