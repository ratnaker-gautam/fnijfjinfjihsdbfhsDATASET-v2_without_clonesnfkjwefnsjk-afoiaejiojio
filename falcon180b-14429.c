//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024
#define M 512
#define PI 3.14159265358979323846

int main() {
    int i, j, k;
    double x[N], y[M];
    complex double X[N], Y[M], Z[M];
    double w, twopi_k, angle;
    complex double c;

    // Generate input signal
    for (i = 0; i < N; i++) {
        x[i] = sin(2 * PI * i / N);
    }

    // Perform FFT
    for (i = 0; i < N; i++) {
        X[i] = x[i];
    }
    for (i = 0; i < M; i++) {
        Y[i] = 0.0;
    }
    for (k = 0; k < N; k++) {
        w = twopi_k = 2 * PI * k / N;
        for (i = 0; i < M; i++) {
            angle = w * i;
            c = cos(angle) - I * sin(angle);
            for (j = 0; j < N; j++) {
                X[j] = X[j] * c;
            }
        }
        for (i = 0; i < M; i++) {
            Y[i] += X[i];
        }
    }

    // Window the FFT output
    for (i = 0; i < M; i++) {
        Y[i] *= 0.5;
    }

    // Perform inverse FFT
    for (i = 0; i < M; i++) {
        X[i] = Y[i];
    }
    for (i = 0; i < N; i++) {
        Y[i] = 0.0;
    }
    for (k = 0; k < M; k++) {
        w = twopi_k = 2 * PI * k / N;
        for (i = 0; i < N; i++) {
            angle = w * i;
            c = cos(angle) + I * sin(angle);
            for (j = 0; j < M; j++) {
                Y[j] += X[j] * c;
            }
        }
    }

    // Print results
    printf("Input signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f\n", x[i]);
    }
    printf("\n");

    printf("FFT output:\n");
    for (i = 0; i < M; i++) {
        printf("%f\n", Y[i]);
    }
    printf("\n");

    return 0;
}