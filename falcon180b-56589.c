//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024
#define M 16

int main() {
    double x[N];
    double y[N];
    double h[M];
    double w[M];
    double f[M];
    double g[M];

    for (int i = 0; i < N; i++) {
        x[i] = sin(2 * M_PI * i / N);
    }

    for (int i = 0; i < M; i++) {
        w[i] = 2 * M_PI * i / N;
        h[i] = sin(w[i]);
    }

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            f[i] += x[j] * h[i - j];
        }
        f[i] /= N;
    }

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            g[i] += h[i - j] * f[j];
        }
        g[i] /= N;
    }

    for (int i = 0; i < N; i++) {
        y[i] = 0;
        for (int j = 0; j < M; j++) {
            y[i] += g[j] * sin(w[j] * i / N);
        }
    }

    for (int i = 0; i < N; i++) {
        printf("%f ", y[i]);
    }

    return 0;
}