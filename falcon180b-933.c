//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define N 1000

// Function to generate a sine wave
void generateSineWave(double* wave, int length) {
    int i;
    for (i = 0; i < length; i++) {
        wave[i] = sin(2 * PI * i / (double)length);
    }
}

// Function to apply a low-pass filter
void lowPassFilter(double* wave, int length, double cutoffFrequency) {
    double alpha = 2 * PI * cutoffFrequency / (double)length;
    double beta = sin(alpha);
    double a0 = 1 - beta;
    double a1 = -2 * beta;
    double b1 = 1;
    double y[length];
    y[0] = wave[0];
    for (int i = 1; i < length; i++) {
        double x = wave[i];
        double yn1 = y[i - 1];
        double yn2 = y[i - 2];
        y[i] = a0 * x + a1 * yn1 + b1 * yn2;
    }
    for (int i = 0; i < length; i++) {
        wave[i] = y[i];
    }
}

// Function to apply a high-pass filter
void highPassFilter(double* wave, int length, double cutoffFrequency) {
    double alpha = 2 * PI * cutoffFrequency / (double)length;
    double beta = sin(alpha);
    double a0 = 1 - beta;
    double a1 = -2 * beta;
    double b1 = 1;
    double y[length];
    y[0] = wave[0];
    for (int i = 1; i < length; i++) {
        double x = wave[i];
        double yn1 = y[i - 1];
        double yn2 = y[i - 2];
        y[i] = a0 * x + a1 * yn1 + b1 * yn2;
    }
    for (int i = 0; i < length; i++) {
        wave[i] = y[i];
    }
}

int main() {
    double wave[N];
    generateSineWave(wave, N);

    // Apply low-pass filter
    lowPassFilter(wave, N, 0.2);
    printf("Low-pass filtered signal:\n");
    for (int i = 0; i < N; i++) {
        printf("%f ", wave[i]);
    }
    printf("\n");

    // Apply high-pass filter
    highPassFilter(wave, N, 0.2);
    printf("High-pass filtered signal:\n");
    for (int i = 0; i < N; i++) {
        printf("%f ", wave[i]);
    }
    printf("\n");

    return 0;
}