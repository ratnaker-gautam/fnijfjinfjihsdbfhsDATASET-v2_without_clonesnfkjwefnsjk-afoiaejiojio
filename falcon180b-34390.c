//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000

int main() {
    double x[N];
    double y[N];
    double z[N];
    double w[N];
    int i;

    // Generate a random signal
    for (i = 0; i < N; i++) {
        x[i] = rand() % 10;
    }

    // Apply a low-pass filter
    for (i = 0; i < N; i++) {
        y[i] = 0.5 * x[i] + 0.5 * y[i-1];
    }

    // Apply a high-pass filter
    for (i = 0; i < N; i++) {
        z[i] = x[i] - y[i];
    }

    // Apply a band-pass filter
    for (i = 0; i < N; i++) {
        w[i] = z[i] - z[i-1];
    }

    // Print the results
    printf("Original signal:\n");
    for (i = 0; i < N; i++) {
        printf("%d ", x[i]);
    }
    printf("\n");

    printf("Low-pass filtered signal:\n");
    for (i = 0; i < N; i++) {
        printf("%d ", y[i]);
    }
    printf("\n");

    printf("High-pass filtered signal:\n");
    for (i = 0; i < N; i++) {
        printf("%d ", z[i]);
    }
    printf("\n");

    printf("Band-pass filtered signal:\n");
    for (i = 0; i < N; i++) {
        printf("%d ", w[i]);
    }
    printf("\n");

    return 0;
}