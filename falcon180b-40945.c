//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000 // number of samples
#define M 16 // number of frequency bins

int main() {
    double x[N]; // input signal
    double X[M]; // frequency domain representation
    double P[M]; // power spectral density
    int i, j, k;

    // generate input signal
    for (i = 0; i < N; i++) {
        x[i] = rand() % 1000 / 1000.0 - 0.5; // random signal between -0.5 and 0.5
    }

    // calculate FFT
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            X[j] = 0;
        }
        for (k = 0; k < N; k++) {
            X[k % M] += x[i] * cos(2 * M_PI * k * i / N);
        }
    }

    // calculate power spectral density
    for (j = 0; j < M; j++) {
        P[j] = 0;
        for (i = 0; i < N; i++) {
            P[j] += X[j] * conj(X[j]) / N;
        }
        P[j] = P[j] / N;
    }

    // print results
    printf("Input signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f ", x[i]);
    }
    printf("\n");

    printf("Frequency domain representation:\n");
    for (j = 0; j < M; j++) {
        printf("%f ", X[j]);
    }
    printf("\n");

    printf("Power spectral density:\n");
    for (j = 0; j < M; j++) {
        printf("%f ", P[j]);
    }
    printf("\n");

    return 0;
}