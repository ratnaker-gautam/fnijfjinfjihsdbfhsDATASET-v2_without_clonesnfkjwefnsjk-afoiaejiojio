//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000 // number of samples
#define M 10 // number of coefficients
#define WIN_SIZE 200 // window size
#define OVERLAP 100 // overlap size

int main() {
    double x[N], y[N], w[WIN_SIZE], h[M];
    int i, j, k, n, m;

    // generate input signal
    for (i = 0; i < N; i++) {
        x[i] = sin(2 * M_PI * i / 50) + rand() / 1000;
    }

    // apply window function
    for (i = 0; i < N; i++) {
        x[i] *= 0.5 * (1 - cos(2 * M_PI * i / N));
    }

    // apply Fourier transform
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            h[j] = 0;
            for (k = i; k < N; k++) {
                h[j] += x[k] * cos(2 * M_PI * j * k / N);
            }
        }
        for (j = 0; j < M; j++) {
            y[i] += h[j] * cos(2 * M_PI * j * i / N);
        }
    }

    // apply inverse Fourier transform
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            h[j] = 0;
            for (k = 0; k < N; k++) {
                h[j] += y[k] * cos(2 * M_PI * j * k / N);
            }
        }
        for (j = 0; j < M; j++) {
            x[i] += h[j] * cos(2 * M_PI * j * i / N);
        }
    }

    // apply window function
    for (i = 0; i < N; i++) {
        x[i] *= 0.5 * (1 - cos(2 * M_PI * i / N));
    }

    // print results
    for (i = 0; i < N; i++) {
        printf("%f\n", x[i]);
    }

    return 0;
}