//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define Fs 44100
#define PI 3.14159265359

int main() {
    double x[N], y[N];
    double t = 0;
    double dt = 1.0 / Fs;
    double f = 440;
    double freq;
    int i;

    // Generate a sine wave
    for (i = 0; i < N; i++) {
        x[i] = sin(2 * PI * f * t);
        t += dt;
    }

    // Perform FFT
    fft(x, N);

    // Print the frequency spectrum
    for (i = 0; i < N/2; i++) {
        freq = i * Fs / N;
        printf("%d: %f\n", i, x[i]);
    }

    return 0;
}

// Perform FFT
void fft(double x[], int n) {
    int i, j, k, l;
    double t;

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (i == j) {
                x[j] = x[j] + x[i];
            } else {
                x[j] = x[j] - x[i];
            }
        }
    }

    for (k = 1; k < n; k *= 2) {
        for (i = 0; i < n; i += 2 * k) {
            for (j = 0; j < k; j++) {
                t = x[i + j];
                x[i + j] = x[i + j + k];
                x[i + j + k] = t;
            }
        }
    }
}