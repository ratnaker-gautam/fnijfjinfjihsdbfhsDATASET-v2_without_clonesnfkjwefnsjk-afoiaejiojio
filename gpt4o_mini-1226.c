//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <portaudio.h>

#define SAMPLE_RATE 44100
#define FREQUENCY 440.0  // Frequency of the sine wave (A4)
#define AMPLITUDE 0.5    // Volume level (0.0 to 1.0)
#define PI 3.14159265358979323846
#define FRAMES_PER_BUFFER 64

typedef struct {
    float phase;    // Current phase
    float phaseIncrement; // Phase increment per sample
} WaveData;

// Callback function to generate sine wave
static int audioCallback(const void *inputBuffer, 
                         void *outputBuffer, 
                         unsigned long framesPerBuffer, 
                         const PaStreamCallbackTimeInfo *timeInfo, 
                         PaStreamCallbackFlags statusFlags, 
                         void *userData) {
    WaveData *data = (WaveData *)userData;
    float *output = (float *)outputBuffer;
    unsigned long i;

    for(i = 0; i < framesPerBuffer; i++) {
        *output++ = (float)(AMPLITUDE * sin(data->phase)); // Left channel
        data->phase += data->phaseIncrement; // Increment phase
        if(data->phase >= 2 * PI) {
            data->phase -= 2 * PI; // Wrap phase
        }
    }
    return paContinue;
}

int main(void) {
    printf("🎶 Welcome to the Awesome Sine Wave Generator! 🎶\n");

    PaError err;
    WaveData waveData;
    waveData.phase = 0.0;
    waveData.phaseIncrement = (2.0 * PI * FREQUENCY) / SAMPLE_RATE;

    // Initialize PortAudio
    err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "Error: PortAudio initialization failed: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    // Open an audio stream
    PaStream *stream;
    err = Pa_OpenDefaultStream(&stream,
                                0,              // No input
                                1,              // Mono output
                                paFloat32,     // Floating point output
                                SAMPLE_RATE,    // Sample rate
                                FRAMES_PER_BUFFER,
                                audioCallback,
                                &waveData);     // Data passed to callback

    if (err != paNoError) {
        fprintf(stderr, "Error: Failed to open stream: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    // Start the audio stream
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error: Failed to start stream: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    printf("🎵 Playing a Sine Wave at %.1f Hz for 5 seconds... 🎵\n", FREQUENCY);
    Pa_Sleep(5000);  // Play for 5 seconds

    // Stop the audio stream
    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error: Failed to stop stream: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    // Close the audio stream
    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error: Failed to close stream: %s\n", Pa_GetErrorText(err));
        return -1;
    }

    // Terminate PortAudio
    Pa_Terminate();
    printf("🎉 Finished playing the sine wave! 🎉\n");

    return 0;
}