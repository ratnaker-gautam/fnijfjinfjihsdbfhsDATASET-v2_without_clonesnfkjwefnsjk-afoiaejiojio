//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: safe
// C Audio Processing Example Program

// Includes necessary libraries
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <portaudio.h>

// Define audio format
#define SAMPLE_RATE   (44100)
#define NUM_CHANNELS  (2)
#define SAMPLE_SIZE   (sizeof(float))

// Define audio buffer size
#define BUFFER_SIZE   (256)

// Define function to generate sine wave
float sine_wave(float frequency, float amplitude, float phase, float time) {
    return amplitude * sin(2 * M_PI * frequency * time + phase);
}

// Define function to generate white noise
float white_noise() {
    return (rand() % 65536) / 32767.0f;
}

// Define function to mix two audio signals
void mix_audio(float *signal1, float *signal2, float *output, int num_frames) {
    for (int i = 0; i < num_frames; i++) {
        output[i] = signal1[i] + signal2[i];
    }
}

// Define callback function for PortAudio
int audio_callback(const void *inputBuffer, void *outputBuffer,
                   unsigned long framesPerBuffer,
                   const PaStreamCallbackTimeInfo* timeInfo,
                   PaStreamCallbackFlags statusFlags,
                   void *userData) {

    // Cast input and output buffers to float arrays
    float *input = (float *)inputBuffer;
    float *output = (float *)outputBuffer;

    // Generate sine wave and white noise
    float sine = sine_wave(1000.0f, 0.5f, 0.0f, timeInfo->outputBufferDacTime);
    float noise = white_noise();

    // Mix sine wave and white noise
    mix_audio(&sine, &noise, output, framesPerBuffer);

    // Return 0 to indicate successful callback
    return 0;
}

int main() {

    // Initialize PortAudio
    PaError err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "Error initializing PortAudio: %s\n", Pa_GetErrorText(err));
        return 1;
    }
    
    // Open PortAudio stream
    PaStream *stream;
    err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, NUM_CHANNELS, paFloat32, SAMPLE_RATE, BUFFER_SIZE, audio_callback, NULL);
    if (err != paNoError) {
        fprintf(stderr, "Error opening PortAudio stream: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return 1;
    }

    // Start PortAudio stream
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error starting PortAudio stream: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return 1;
    }

    // Wait for user input to stop the stream
    printf("Press Enter to stop the audio...\n");
    getchar();

    // Stop and close PortAudio stream
    Pa_StopStream(stream);
    Pa_CloseStream(stream);

    // Terminate PortAudio
    Pa_Terminate();

    return 0;
}