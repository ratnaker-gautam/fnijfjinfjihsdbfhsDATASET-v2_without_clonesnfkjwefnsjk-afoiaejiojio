//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define Fs 44100
#define Fc 1000
#define Ts (1.0/Fs)

int main() {
    // Initialize variables
    double x[N], y[N], h[N], H[N];
    int i, n;

    // Generate signal
    for (i = 0; i < N; i++) {
        x[i] = sin(2*M_PI*i*Fc*Ts);
    }

    // Apply low-pass filter
    for (i = 0; i < N; i++) {
        h[i] = 1.0;
        H[i] = 0.0;
    }

    for (i = 0; i < N/2; i++) {
        h[i] = 1.0 - 2.0*i/N;
        H[i] = 2.0*h[i] - 1.0;
    }

    for (i = N/2; i < N; i++) {
        h[i] = 1.0;
        H[i] = 0.0;
    }

    for (i = 0; i < N; i++) {
        y[i] = 0.0;
    }

    for (i = 0; i < N; i++) {
        n = 0;
        while (n < N) {
            y[i] += x[n]*h[n];
            n++;
        }
    }

    // Print results
    for (i = 0; i < N; i++) {
        printf("%f\n", y[i]);
    }

    return 0;
}