//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define NUM_SAMPLES 44100
#define PI 3.14159265358979323846

// Function to generate a sine wave
void generateSineWave(double* buffer, int numSamples) {
    double frequency = 440.0; // Hz
    double amplitude = 0.5;
    double phase = 0.0;
    double deltaPhase = 2.0 * PI * frequency / SAMPLE_RATE;

    for (int i = 0; i < numSamples; i++) {
        double sample = amplitude * sin(phase);
        buffer[i] = sample;
        phase += deltaPhase;
    }
}

// Function to apply a low-pass filter
void lowPassFilter(double* buffer, int numSamples, double cutoffFrequency) {
    double a = 1.0 / (1.0 + 2.0 * PI * cutoffFrequency / SAMPLE_RATE);
    double b = -a;

    for (int i = 0; i < numSamples; i++) {
        double y = a * buffer[i] + b * buffer[i - 1];
        buffer[i] = y;
    }
}

// Function to apply a high-pass filter
void highPassFilter(double* buffer, int numSamples, double cutoffFrequency) {
    double a = 1.0 - 2.0 * PI * cutoffFrequency / SAMPLE_RATE;
    double b = -a;

    for (int i = 0; i < numSamples; i++) {
        double y = a * buffer[i] - b * buffer[i - 1];
        buffer[i] = y;
    }
}

// Function to apply a band-pass filter
void bandPassFilter(double* buffer, int numSamples, double centerFrequency, double bandwidth) {
    double lowCutoff = centerFrequency - bandwidth / 2.0;
    double highCutoff = centerFrequency + bandwidth / 2.0;

    lowPassFilter(buffer, numSamples, lowCutoff);
    highPassFilter(buffer, numSamples, highCutoff);
}

int main() {
    double buffer[NUM_SAMPLES];
    generateSineWave(buffer, NUM_SAMPLES);

    lowPassFilter(buffer, NUM_SAMPLES, 1000.0);
    highPassFilter(buffer, NUM_SAMPLES, 1000.0);
    bandPassFilter(buffer, NUM_SAMPLES, 1000.0, 500.0);

    for (int i = 0; i < NUM_SAMPLES; i++) {
        printf("%f\n", buffer[i]);
    }

    return 0;
}