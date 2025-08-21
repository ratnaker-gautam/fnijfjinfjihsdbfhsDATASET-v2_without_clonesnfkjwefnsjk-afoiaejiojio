//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define PI 3.14159265358979323846
#define N 1024
#define Fs 44100
#define Fc 440

int main() {
    double x[N];
    double y[N];
    double h[N];
    double fc;
    int i;

    // Initialize filter coefficients
    for (i = 0; i < N; i++) {
        h[i] = 0;
    }
    h[0] = 1;

    // Calculate filter cutoff frequency
    fc = Fc / Fs;

    // Calculate filter coefficients
    for (i = 1; i < N; i++) {
        h[i] = 2 * h[i - 1] * cos(2 * PI * fc * i / Fs);
    }

    // Generate input signal
    for (i = 0; i < N; i++) {
        x[i] = sin(2 * PI * Fc * i / Fs);
    }

    // Apply filter
    for (i = 0; i < N; i++) {
        y[i] = h[0] * x[i];
        for (int j = 1; j < N; j++) {
            y[i] += h[j] * x[i - j];
        }
    }

    // Print results
    printf("Input signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f\n", x[i]);
    }

    printf("\nOutput signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f\n", y[i]);
    }

    return 0;
}