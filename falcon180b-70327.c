//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define Fs 44100
#define Fc 1000
#define PI 3.14159265358979323846

int main() {
    int i, n;
    double x[N], y[N], t, freq, w, sum = 0;
    double amp = 0.5, phase = 0;
    double sine_wave[N];

    // Generate a sine wave of frequency 1000 Hz
    for (i = 0; i < N; i++) {
        t = (double)i / Fs;
        freq = Fc * t;
        w = 2 * PI * freq;
        sine_wave[i] = amp * sin(w + phase);
        if (sine_wave[i] > 1) {
            sine_wave[i] = 1;
        } else if (sine_wave[i] < -1) {
            sine_wave[i] = -1;
        }
    }

    // Apply a low-pass filter to the sine wave
    for (i = 0; i < N; i++) {
        x[i] = sine_wave[i];
    }
    for (i = 0; i < N; i++) {
        y[i] = 0;
        for (n = 0; n < N; n++) {
            y[i] += x[(i - n + N) % N] * (0.5 - 0.5 * cos(2 * PI * (double)n / N));
        }
    }

    // Print the original and filtered sine waves
    printf("Original sine wave:\n");
    for (i = 0; i < N; i++) {
        printf("%f\n", sine_wave[i]);
    }
    printf("\nFiltered sine wave:\n");
    for (i = 0; i < N; i++) {
        printf("%f\n", y[i]);
    }

    return 0;
}