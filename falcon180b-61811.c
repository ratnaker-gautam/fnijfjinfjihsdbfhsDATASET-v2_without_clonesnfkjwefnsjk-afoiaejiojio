//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024
#define Fs 44100
#define Fc 440
#define Ts 1/Fs

int main() {
    double x[N];
    double y[N];
    double w[N];
    double theta;
    double dt;
    int i;
    int n;
    int k;
    int j;
    int M;
    double pi;

    pi = 4.0 * atan(1.0);

    /* Generate a sine wave */
    theta = 2.0 * pi * Fc / Fs;
    dt = 2.0 * pi / (N / 2.0);
    for (n = 0; n < N; n++) {
        x[n] = sin(theta);
        theta += dt;
    }

    /* Apply a low-pass filter */
    for (n = 0; n < N; n++) {
        y[n] = 0.0;
        for (k = 0; k < N; k++) {
            w[k] = exp(-2.0 * pi * (n - k) * dt);
            y[n] += x[k] * w[k];
        }
    }

    /* Plot the results */
    M = (int) (0.5 * Fs);
    for (i = 0; i < M; i++) {
        printf("%d ", i);
        for (j = 0; j < N; j++) {
            printf("%d ", (int) (0.5 + (y[j])));
        }
        printf("\n");
    }

    return 0;
}