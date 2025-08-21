//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define Fs 44100
#define Fc 1000
#define PI 3.1415926535897932384626

int main() {
    double x[N], y[N], h[N];
    double freq, t, dt;
    int i, j;

    // Generate a sine wave with frequency Fc
    for (i = 0; i < N; i++) {
        t = (double)i / Fs;
        x[i] = sin(2 * PI * Fc * t);
    }

    // Design a low-pass filter with cutoff frequency Fc
    for (i = 0; i < N; i++) {
        freq = (double)i / Fs;
        if (freq < Fc) {
            h[i] = 1.0;
        } else {
            h[i] = 0.0;
        }
    }

    // Convolve the filter with the signal
    for (i = 0; i < N; i++) {
        y[i] = 0.0;
    }
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            dt = (double)i - (double)j;
            if (dt >= 0) {
                y[i] += x[j] * h[j];
            }
        }
    }

    // Plot the original and filtered signals
    for (i = 0; i < N; i++) {
        printf("%f\n", x[i]);
    }
    printf("\n");
    for (i = 0; i < N; i++) {
        printf("%f\n", y[i]);
    }

    return 0;
}