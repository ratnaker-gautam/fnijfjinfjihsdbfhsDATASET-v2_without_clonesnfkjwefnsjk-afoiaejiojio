//Falcon2-11B DATASET v1.0 Category: Digital signal processing ; Style: rigorous
#include <stdio.h>
#include <math.h>

// Define the size of the input signal
#define N 100

// Define the cutoff frequency of the filter
#define Fc 0.5

// Define the sampling frequency of the input signal
#define Fs 1000

// Define the filter coefficients
double h[N] = {
    1.0, 2.0, 1.0,
    2.0, 4.0, 2.0,
    1.0, 2.0, 1.0
};

// Define the input signal
double x[N] = {
    1.0, 0.5, -0.5,
    0.5, -1.0, 1.0,
    -0.5, 1.0, -0.5
};

// Define the output signal
double y[N];

int main() {
    // Apply the filter to the input signal
    for (int i = 0; i < N; i++) {
        double t = i / (double) N * Fs;
        double w = 2.0 * M_PI * Fc * t;
        y[i] = x[i] * h[i] * exp(-w * w);
    }

    // Print the output signal
    printf("Input Signal:\n");
    for (int i = 0; i < N; i++) {
        printf("%.2f ", x[i]);
    }
    printf("\n");

    printf("Filtered Signal:\n");
    for (int i = 0; i < N; i++) {
        printf("%.2f ", y[i]);
    }
    printf("\n");

    return 0;
}