//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 256 // number of samples
#define M 16 // number of taps

int main() {
    int i, j;
    float x[N], y[N], h[M];
    float sum = 0;

    // generate input signal
    for (i = 0; i < N; i++) {
        x[i] = sin(2 * M_PI * i / 8);
    }

    // generate filter coefficients
    for (i = 0; i < M; i++) {
        h[i] = 0.5 * (1 - cos(2 * M_PI * i / M));
    }

    // convolution
    for (i = 0; i < N; i++) {
        sum = 0;
        for (j = 0; j < M; j++) {
            sum += h[j] * x[(i - j + N) % N];
        }
        y[i] = sum;
    }

    // print results
    printf("Input signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f ", x[i]);
    }
    printf("\n");

    printf("Filter coefficients:\n");
    for (i = 0; i < M; i++) {
        printf("%f ", h[i]);
    }
    printf("\n");

    printf("Output signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f ", y[i]);
    }
    printf("\n");

    return 0;
}