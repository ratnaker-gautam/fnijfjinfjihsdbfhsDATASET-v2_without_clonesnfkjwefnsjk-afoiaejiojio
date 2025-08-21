//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <complex.h>
#include <portaudio.h>

#define SAMPLE_RATE 44100
#define NUM_CHANNELS 1
#define BUFFER_SIZE 1024
#define PI 3.14159265358979323846

// Recursive function to generate a sine wave
double sine_wave(double frequency, double amplitude, double phase, double time, int depth) {
    if (depth == 0) {
        return 0;
    } else {
        return amplitude * sin(2 * PI * frequency * time + phase) + sine_wave(frequency * 2, amplitude / 2, phase + PI / 2, time, depth - 1);
    }
}

// Recursive function to generate a sawtooth wave
double sawtooth_wave(double frequency, double amplitude, double phase, double time, int depth) {
    if (depth == 0) {
        return 0;
    } else {
        return amplitude * (2 * fmod(frequency * time + phase, 1) - 1) + sawtooth_wave(frequency * 2, amplitude / 2, phase + PI / 2, time, depth - 1);
    }
}

// Recursive function to generate a square wave
double square_wave(double frequency, double amplitude, double phase, double time, int depth) {
    if (depth == 0) {
        return 0;
    } else {
        return amplitude * signbit(sin(2 * PI * frequency * time + phase)) + square_wave(frequency * 2, amplitude / 2, phase + PI / 2, time, depth - 1);
    }
}

// Recursive function to generate a triangle wave
double triangle_wave(double frequency, double amplitude, double phase, double time, int depth) {
    if (depth == 0) {
        return 0;
    } else {
        return amplitude * fabs(2 * fmod(frequency * time + phase, 1) - 1) + triangle_wave(frequency * 2, amplitude / 2, phase + PI / 2, time, depth - 1);
    }
}

// Callback function for PortAudio
int callback(const void *inputBuffer, void *outputBuffer, unsigned long framesPerBuffer,
                     const PaStreamCallbackTimeInfo* timeInfo, PaStreamCallbackFlags statusFlags,
                     void *userData) {
    double *output = (double *) outputBuffer;
    int depth = *(int *) userData;

    for (int i = 0; i < framesPerBuffer; i++) {
        double time = (double) i / SAMPLE_RATE;
        output[i] = sine_wave(440, 0.5, 0, time, depth) +
                   sawtooth_wave(440, 0.25, 0, time, depth) +
                   square_wave(440, 0.125, 0, time, depth) +
                   triangle_wave(440, 0.0625, 0, time, depth);
    }

    return paContinue;
}

int main(void) {
    int depth = 5;

    PaStream *stream;
    PaError err;

    err = Pa_Initialize();
    if (err != paNoError) {
        printf("Error: %s\n", Pa_GetErrorText(err));
        return err;
    }

    err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, NUM_CHANNELS, paFloat32, SAMPLE_RATE, BUFFER_SIZE, callback, &depth);
    if (err != paNoError) {
        printf("Error: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return err;
    }

    err = Pa_StartStream(stream);
    if (err != paNoError) {
        printf("Error: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return err;
    }

    while (Pa_IsStreamActive(stream)) {
        Pa_Sleep(100);
    }

    err = Pa_StopStream(stream);
    if (err != paNoError) {
        printf("Error: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return err;
    }

    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        printf("Error: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return err;
    }

    Pa_Terminate();

    return 0;
}