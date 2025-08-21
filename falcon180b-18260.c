//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define Fs 44100
#define Fc 1000
#define Ts 1/Fs

int main() {
    float x[N], y[N];
    float h[N];
    int i, n;
    float sum = 0;

    // Generate a low-pass filter impulse response
    for (i = 0; i < N; i++) {
        h[i] = 0;
    }
    h[0] = 1;
    for (i = 1; i < N/2; i++) {
        h[i] = 2*h[i-1] - h[N-i];
    }
    for (i = N/2; i < N; i++) {
        h[i] = 2*h[N-i-1] - h[i-N/2];
    }

    // Generate a sine wave input signal
    for (i = 0; i < N; i++) {
        x[i] = sin(2*M_PI*Fc*i/Fs);
    }

    // Apply the filter to the input signal
    for (i = 0; i < N; i++) {
        sum = 0;
        for (n = 0; n < N; n++) {
            sum += x[n]*h[i-n];
        }
        y[i] = sum;
    }

    // Print the input and output signals
    printf("Input signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f\n", x[i]);
    }
    printf("\n");
    printf("Output signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f\n", y[i]);
    }

    return 0;
}