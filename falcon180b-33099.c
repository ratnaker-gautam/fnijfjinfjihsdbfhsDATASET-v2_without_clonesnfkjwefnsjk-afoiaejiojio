//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define PI 3.14159265358979323846

int main() {
    double x[N], y[N], z[N];
    int i, j;

    // Generate a sine wave
    for (i = 0; i < N; i++) {
        x[i] = sin(2 * PI * i / N);
    }

    // Apply a low-pass filter
    for (i = 0; i < N; i++) {
        y[i] = 0;
        for (j = 0; j < N; j++) {
            y[i] += x[j] * (1 - (2 * (i - j) / N));
        }
    }

    // Apply a high-pass filter
    for (i = 0; i < N; i++) {
        z[i] = 0;
        for (j = 0; j < N; j++) {
            z[i] += x[j] * (2 * (i - j) / N);
        }
    }

    // Print the results
    printf("Original signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f ", x[i]);
    }
    printf("\n");

    printf("Low-pass filtered signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f ", y[i]);
    }
    printf("\n");

    printf("High-pass filtered signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f ", z[i]);
    }
    printf("\n");

    return 0;
}