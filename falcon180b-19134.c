//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int N = 100;   // Sample size
    float x[N];    // Input signal
    float y[N];    // Output signal
    float h[N];    // Impulse response
    float sum = 0; // Accumulator for convolution

    // Generate input signal
    for (int i = 0; i < N; i++) {
        x[i] = rand() % 100;
    }

    // Generate impulse response
    for (int i = 0; i < N; i++) {
        h[i] = rand() % 100;
    }

    // Perform convolution
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            sum += x[j] * h[i-j];
        }
        y[i] = sum;
        sum = 0;
    }

    // Print results
    printf("Input Signal:\n");
    for (int i = 0; i < N; i++) {
        printf("%d ", x[i]);
    }
    printf("\n");

    printf("Impulse Response:\n");
    for (int i = 0; i < N; i++) {
        printf("%d ", h[i]);
    }
    printf("\n");

    printf("Output Signal:\n");
    for (int i = 0; i < N; i++) {
        printf("%d ", y[i]);
    }
    printf("\n");

    return 0;
}