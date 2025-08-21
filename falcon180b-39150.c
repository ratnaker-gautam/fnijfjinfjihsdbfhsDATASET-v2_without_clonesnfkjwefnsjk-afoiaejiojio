//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 8
#define PI 3.14159265358979323846

int main() {
    int i;
    float x[N], y[N], t[N];
    float sum = 0.0;

    // Generate a sine wave
    for (i = 0; i < N; i++) {
        t[i] = (float)i / (float)N * 2.0 * PI;
        x[i] = sin(t[i]);
        y[i] = sin(2.0 * t[i]);
    }

    // Compute the discrete Fourier transform
    for (i = 0; i < N; i++) {
        sum = 0.0;
        for (int j = 0; j < N; j++) {
            sum += x[j] * cos(2.0 * PI * i * j / N);
        }
        x[i] = sum;
    }

    // Compute the inverse discrete Fourier transform
    for (i = 0; i < N; i++) {
        sum = 0.0;
        for (int j = 0; j < N; j++) {
            sum += x[j] * cos(2.0 * PI * i * j / N);
        }
        y[i] = sum;
    }

    // Print the results
    printf("Original signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f ", x[i]);
    }
    printf("\n");

    printf("DFT of signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f ", x[i]);
    }
    printf("\n");

    printf("Inverse DFT of signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f ", y[i]);
    }
    printf("\n");

    return 0;
}