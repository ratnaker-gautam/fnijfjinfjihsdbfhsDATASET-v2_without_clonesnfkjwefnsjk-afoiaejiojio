//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SIZE 1024
#define PI 3.14159265359

int main() {
    int i, j;
    float x[SIZE], y[SIZE], z[SIZE];

    // Initialize arrays
    for (i = 0; i < SIZE; i++) {
        x[i] = 0;
        y[i] = 0;
        z[i] = 0;
    }

    // Generate sine wave
    for (i = 0; i < SIZE; i++) {
        x[i] = sin(i * PI / SIZE);
    }

    // Apply FFT
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            y[j] += x[i] * cos(i * j * PI / SIZE);
        }
    }

    // Apply IFFT
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            z[j] += y[i] * cos(i * j * PI / SIZE);
        }
    }

    // Print results
    printf("Original Signal:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%f ", x[i]);
    }

    printf("\nFFT:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%f ", y[i]);
    }

    printf("\nIFFT:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%f ", z[i]);
    }

    return 0;
}