//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define SAMPLE_SIZE 1024
#define PI 3.14159265358979323846

int main() {
    int i, j, k;
    double sample_freq;
    double t;
    double w;
    double x[SAMPLE_SIZE];
    double y[SAMPLE_SIZE];
    double h[5] = {1, -1, 1, -1, 0.2};
    double z[5];
    double freq = 440; // Hz
    double amp = 0.5;
    double phase = 0;

    // Initialize the filter coefficients
    for (i = 0; i < 5; i++) {
        z[i] = 0;
    }

    // Generate a sine wave
    for (i = 0; i < SAMPLE_SIZE; i++) {
        t = (double)i / SAMPLE_RATE;
        x[i] = amp * sin(2 * PI * freq * t + phase);
    }

    // Apply the filter
    for (i = 0; i < SAMPLE_SIZE; i++) {
        for (j = 0; j < 5; j++) {
            z[j] += h[j] * x[i];
        }
        y[i] = z[0];
        for (j = 0; j < 5; j++) {
            z[j] -= h[j] * y[i - j];
        }
    }

    // Plot the results
    for (i = 0; i < SAMPLE_SIZE; i++) {
        printf("%f %f\n", x[i], y[i]);
    }

    return 0;
}