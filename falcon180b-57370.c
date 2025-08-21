//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024
#define M 1024

int main() {
    double x[N];
    double y[M];
    double w[M];
    double h[M];

    // Generate signal
    for (int i = 0; i < N; i++) {
        x[i] = sin(2 * M_PI * i / 100.0);
    }

    // Apply windowing
    for (int i = 0; i < M; i++) {
        w[i] = 0.0;
        for (int j = 0; j < N; j++) {
            w[i] += x[j] * cos(2 * M_PI * i * j / N);
        }
    }

    // Apply FFT
    for (int i = 0; i < M; i++) {
        h[i] = 0.0;
        for (int j = 0; j < N; j++) {
            h[i] += w[j] * cos(2 * M_PI * i * j / N);
        }
    }

    // Filter
    for (int i = 0; i < M; i++) {
        y[i] = 0.0;
        for (int j = 0; j < N; j++) {
            y[i] += h[j] * x[i - j];
        }
    }

    // Apply inverse FFT
    for (int i = 0; i < M; i++) {
        x[i] = 0.0;
        for (int j = 0; j < N; j++) {
            x[i] += y[j] * cos(2 * M_PI * i * j / N);
        }
    }

    // Output filtered signal
    for (int i = 0; i < N; i++) {
        printf("%f\n", x[i]);
    }

    return 0;
}