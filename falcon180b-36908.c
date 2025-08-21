//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024
#define PI 3.14159265358979323846

int main() {
    double x[N], y[N], z[N];
    int i, j;
    complex double w[N];
    complex double temp;
    complex double sum;

    // Initialize signal
    for (i = 0; i < N; i++) {
        x[i] = 0.0;
        y[i] = 0.0;
        z[i] = 0.0;
    }

    // Initialize window function
    for (i = 0; i < N; i++) {
        w[i] = 0.0;
    }

    // Apply window function
    for (i = 0; i < N; i++) {
        w[i] = 0.5 * cos(2 * PI * i / N) + 0.5 * I * sin(2 * PI * i / N);
    }

    // Apply FFT
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            sum = 0.0;
            for (int k = 0; k < N; k++) {
                temp = w[k] * x[k * N + j];
                sum += temp;
            }
            y[i * N + j] = sum;
        }
    }

    // Apply inverse FFT
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            temp = 0.0;
            for (int k = 0; k < N; k++) {
                temp += w[k * N + i] * y[k * N + j];
            }
            z[i * N + j] = temp;
        }
    }

    // Output results
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%f %f\n", creal(z[i * N + j]), cimag(z[i * N + j]));
        }
    }

    return 0;
}