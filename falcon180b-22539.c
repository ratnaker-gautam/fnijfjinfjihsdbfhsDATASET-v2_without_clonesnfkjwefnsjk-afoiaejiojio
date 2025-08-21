//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024   // Number of samples
#define Fs 44100 // Sampling frequency

// Define the sine wave frequency
#define FREQ 440

// Define the duration of the signal in seconds
#define DURATION 5

// Define the time step
#define TS (1.0 / Fs)

int main() {

    // Allocate memory for the time array
    double *t = (double*) malloc(N * sizeof(double));

    // Allocate memory for the sine wave
    double *y = (double*) malloc(N * sizeof(double));

    // Initialize the time array
    for (int n = 0; n < N; n++) {
        t[n] = (double) n * TS;
    }

    // Initialize the sine wave
    for (int n = 0; n < N; n++) {
        y[n] = sin(2 * M_PI * FREQ * t[n]);
    }

    // Print the time and sine wave arrays
    printf("Time array:\n");
    for (int n = 0; n < N; n++) {
        printf("%lf\n", t[n]);
    }

    printf("\nSine wave:\n");
    for (int n = 0; n < N; n++) {
        printf("%lf\n", y[n]);
    }

    // Free the memory allocated for the arrays
    free(t);
    free(y);

    return 0;
}