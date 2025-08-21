//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 256

int main() {
    int i, j;
    float x[N], y[N], z[N];

    // generate a sine wave
    for (i = 0; i < N; i++) {
        x[i] = sin(2 * M_PI * i / N);
    }

    // apply a low-pass filter
    for (i = 0; i < N; i++) {
        y[i] = 0.0;
        for (j = 0; j < N; j++) {
            y[i] += x[j] * cos(2 * M_PI * j * i / N);
        }
    }

    // apply a high-pass filter
    for (i = 0; i < N; i++) {
        z[i] = 0.0;
        for (j = 0; j < N; j++) {
            z[i] += x[j] * sin(2 * M_PI * j * i / N);
        }
    }

    // print the results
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