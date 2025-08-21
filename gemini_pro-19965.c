//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#define N 1024 // Signal length

// Input signal
float x[N];

// Output signal (after convolution)
float y[N];

// Convolution kernel
float h[5] = {0.1, 0.2, 0.3, 0.2, 0.1};

// Perform convolution using a direct implementation
void convolution() {
    int i, j, k;
    for (i = 0; i < N; i++) {
        y[i] = 0;
        for (j = 0; j < 5; j++) { // Kernel length
            k = i - j; // Index of the input signal
            if (k >= 0 && k < N) { // Check if within bounds
                y[i] += h[j] * x[k]; // Multiply and accumulate
            }
        }
    }
}

// Plot the input and output signals
void plotSignals() {
    int i;
    // Header
    printf("Input Signal:\n");
    for (i = 0; i < 10; i++) {
        printf("%f ", x[i]);
    }
    printf("\n");

    // Header
    printf("Output Signal (after Convolution):\n");
    for (i = 0; i < 10; i++) {
        printf("%f ", y[i]);
    }
    printf("\n");
}

int main() {
    // Generate a random input signal
    for (int i = 0; i < N; i++) {
        x[i] = (float)rand() / (float)RAND_MAX;
    }

    // Perform convolution
    convolution();

    // Plot the input and output signals
    plotSignals();

    return 0;
}