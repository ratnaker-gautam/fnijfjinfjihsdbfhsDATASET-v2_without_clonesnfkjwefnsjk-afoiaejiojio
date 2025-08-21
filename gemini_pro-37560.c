//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: random
#include <portaudio.h>
#include <math.h>
#include <stdio.h>

#define NUM_CHANNELS 2
#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 512

typedef struct {
    float frequency;
    float amplitude;
    float phase;
} SineWave;

SineWave sineWaves[NUM_CHANNELS];

// Generate a sine wave.
void generateSineWave(SineWave *sineWave, float frequency, float amplitude) {
    sineWave->frequency = frequency;
    sineWave->amplitude = amplitude;
    sineWave->phase = 0.0f;
}

// Callback function for PortAudio.
int callback(const void *inputBuffer, void *outputBuffer,
             unsigned long framesPerBuffer,
             const PaStreamCallbackTimeInfo* timeInfo,
             PaStreamCallbackFlags statusFlags,
             void *userData) {

    float *in = (float *)inputBuffer;
    float *out = (float *)outputBuffer;
    
    (void)timeInfo; /* Prevent unused variable warnings. */
    (void)statusFlags;
    (void)userData;

    for (unsigned int i = 0; i < framesPerBuffer; i++) {
        for (unsigned int j = 0; j < NUM_CHANNELS; j++) {
            out[i * NUM_CHANNELS + j] = 0.0f;
            out[i * NUM_CHANNELS + j] += sineWaves[j].amplitude * sinf(2.0f * M_PI * sineWaves[j].frequency * (float)i / (float)SAMPLE_RATE + sineWaves[j].phase);
        }
    }

    for (unsigned int j = 0; j < NUM_CHANNELS; j++) {
        sineWaves[j].phase += 2.0f * M_PI * sineWaves[j].frequency * (float)framesPerBuffer / (float)SAMPLE_RATE;
    }

    return 0;
}

int main() {
    // Initialize PortAudio.
    PaError err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "Error initializing PortAudio: %s\n", Pa_GetErrorText(err));
        return 1;
    }

    // Open an output stream.
    PaStream *stream;
    err = Pa_OpenDefaultStream(&stream, 0, NUM_CHANNELS, paFloat32, SAMPLE_RATE, FRAMES_PER_BUFFER, callback, NULL);
    if (err != paNoError) {
        fprintf(stderr, "Error opening output stream: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return 1;
    }

    // Initialize the sine waves.
    generateSineWave(&sineWaves[0], 440.0f, 0.5f);
    generateSineWave(&sineWaves[1], 880.0f, 0.5f);

    // Start the stream.
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error starting stream: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return 1;
    }

    // Wait for the user to press enter.
    printf("Press enter to stop the program.\n");
    getchar();

    // Stop the stream.
    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error stopping stream: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return 1;
    }

    // Close the stream.
    Pa_CloseStream(stream);

    // Terminate PortAudio.
    Pa_Terminate();

    return 0;
}