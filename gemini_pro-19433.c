//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <complex.h>
#include <portaudio.h>

#define NUM_CHANNELS 2
#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 1024

typedef struct {
    float *inputBuffer;
    float *outputBuffer;
    int bufferSize;
    int numChannels;
    float sampleRate;
} AudioData;

// Function to initialize the audio data structure
AudioData *initAudioData(int bufferSize, int numChannels, float sampleRate) {
    AudioData *data = malloc(sizeof(AudioData));
    if (!data) {
        return NULL;
    }

    data->inputBuffer = malloc(bufferSize * numChannels * sizeof(float));
    if (!data->inputBuffer) {
        free(data);
        return NULL;
    }

    data->outputBuffer = malloc(bufferSize * numChannels * sizeof(float));
    if (!data->outputBuffer) {
        free(data->inputBuffer);
        free(data);
        return NULL;
    }

    data->bufferSize = bufferSize;
    data->numChannels = numChannels;
    data->sampleRate = sampleRate;

    return data;
}

// Function to free the audio data structure
void freeAudioData(AudioData *data) {
    if (!data) {
        return;
    }

    free(data->inputBuffer);
    free(data->outputBuffer);
    free(data);
}

// Function to process the audio data
int processAudioData(AudioData *data) {
    // Get the number of channels and the buffer size
    int numChannels = data->numChannels;
    int bufferSize = data->bufferSize;

    // Get the input and output buffers
    float *inputBuffer = data->inputBuffer;
    float *outputBuffer = data->outputBuffer;

    // Process the audio data
    for (int i = 0; i < bufferSize; i++) {
        // Get the input sample
        float inputSample = inputBuffer[i * numChannels];

        // Process the input sample
        float outputSample = inputSample * 0.5;

        // Set the output sample
        outputBuffer[i * numChannels] = outputSample;
    }

    return 0;
}

// Function to handle the audio callback
int audioCallback(const void *inputBuffer, void *outputBuffer,
                   unsigned long framesPerBuffer,
                   const PaStreamCallbackTimeInfo* timeInfo,
                   PaStreamCallbackFlags statusFlags,
                   void *userData) {
    // Get the audio data structure
    AudioData *data = (AudioData *)userData;

    // Process the audio data
    processAudioData(data);

    // Get the input and output buffers
    float *inputPtr = (float *)inputBuffer;
    float *outputPtr = (float *)outputBuffer;

    // Copy the output buffer to the input buffer
    memcpy(inputPtr, outputPtr, framesPerBuffer * NUM_CHANNELS * sizeof(float));

    return paContinue;
}

int main(int argc, char *argv[]) {
    // Initialize PortAudio
    PaError err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "Error initializing PortAudio: %s\n", Pa_GetErrorText(err));
        return 1;
    }

    // Open the default audio input and output devices
    PaStream *stream;
    err = Pa_OpenDefaultStream(&stream,
                               NUM_CHANNELS,
                               NUM_CHANNELS,
                               paFloat32,
                               SAMPLE_RATE,
                               FRAMES_PER_BUFFER,
                               audioCallback,
                               NULL);
    if (err != paNoError) {
        fprintf(stderr, "Error opening audio stream: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return 1;
    }

    // Initialize the audio data structure
    AudioData *data = initAudioData(FRAMES_PER_BUFFER, NUM_CHANNELS, SAMPLE_RATE);
    if (!data) {
        fprintf(stderr, "Error initializing audio data\n");
        Pa_CloseStream(stream);
        Pa_Terminate();
        return 1;
    }

    // Start the audio stream
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error starting audio stream: %s\n", Pa_GetErrorText(err));
        freeAudioData(data);
        Pa_CloseStream(stream);
        Pa_Terminate();
        return 1;
    }

    // Wait for the user to press Enter
    printf("Press Enter to quit...\n");
    getchar();

    // Stop the audio stream
    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error stopping audio stream: %s\n", Pa_GetErrorText(err));
        freeAudioData(data);
        Pa_CloseStream(stream);
        Pa_Terminate();
        return 1;
    }

    // Close the audio stream
    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Error closing audio stream: %s\n", Pa_GetErrorText(err));
        freeAudioData(data);
        Pa_Terminate();
        return 1;
    }

    // Terminate PortAudio
    Pa_Terminate();

    // Free the audio data structure
    freeAudioData(data);

    return 0;
}