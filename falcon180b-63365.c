//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // number of samples
#define FS 44100 // sampling frequency
#define PI 3.14159265358979323846

int main() {
    float x[N], y[N], freq, amp, phase;
    int i, j, k;

    // generate a sine wave
    for (i = 0; i < N; i++) {
        x[i] = sin(2 * PI * 440 * i / FS);
    }

    // apply a low-pass filter
    for (i = 0; i < N; i++) {
        y[i] = 0;
        for (j = 0; j < N; j++) {
            y[i] += x[j] * (float)sin(2 * PI * j * i / N);
        }
    }

    // apply a high-pass filter
    for (i = 0; i < N; i++) {
        y[i] = 0;
        for (j = 0; j < N; j++) {
            y[i] -= x[j] * (float)sin(2 * PI * j * i / N);
        }
    }

    // apply a band-pass filter
    for (i = 0; i < N; i++) {
        y[i] = 0;
        for (j = 0; j < N; j++) {
            y[i] += x[j] * (float)sin(2 * PI * (j - i) / N);
        }
    }

    // plot the results
    for (i = 0; i < N; i++) {
        printf("%f\n", x[i]);
    }

    for (i = 0; i < N; i++) {
        printf("%f\n", y[i]);
    }

    return 0;
}