//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024 // Number of samples

int main() {

    float x[N]; // Input signal
    float y[N]; // Output signal
    float h[N]; // Impulse response
    float w[N]; // Frequency response

    // Create a low-pass filter
    int i;
    for (i = 0; i < N; i++) {
        h[i] = 0.5 - 0.5 * cos(2 * M_PI * i / N);
    }

    // Create a sine wave input signal
    for (i = 0; i < N; i++) {
        x[i] = sin(2 * M_PI * 50 * i / N);
    }

    // Apply the filter to the input signal
    for (i = 0; i < N; i++) {
        y[i] = 0;
        for (int j = 0; j < N; j++) {
            y[i] += x[j] * h[j - i];
        }
    }

    // Calculate the frequency response of the filter
    for (i = 0; i < N; i++) {
        w[i] = 0;
        for (int j = 0; j < N; j++) {
            w[i] += h[j] * cos(2 * M_PI * j * i / N);
        }
    }

    // Print the input, output, and frequency response signals
    for (i = 0; i < N; i++) {
        printf("%f ", x[i]);
    }
    printf("\n");

    for (i = 0; i < N; i++) {
        printf("%f ", y[i]);
    }
    printf("\n");

    for (i = 0; i < N; i++) {
        printf("%f ", w[i]);
    }
    printf("\n");

    return 0;
}