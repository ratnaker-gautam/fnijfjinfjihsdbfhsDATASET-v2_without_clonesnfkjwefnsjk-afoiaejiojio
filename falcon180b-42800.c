//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define PI 3.14159265358979323846
#define N 1024
#define Fs 44100
#define Fc 440
#define Ts 1/Fs

int main() {

    int i, j, k, n;
    double x[N], y[N];
    complex double X[N], Y[N];

    // Generate a sine wave with frequency Fc
    for(n = 0; n < N; n++) {
        x[n] = sin(2*PI*Fc*n*Ts);
    }

    // Perform FFT
    for(n = 0; n < N; n++) {
        X[n] = 0;
        for(k = 0; k < N; k++) {
            X[n] += x[k] * cexp(-2*PI*I*k*n/N);
        }
    }

    // Apply low-pass filter
    for(n = 0; n < N; n++) {
        Y[n] = creal(X[n]) * 0.5;
        Y[n] = Y[n] + 0.5*cimag(X[n]) * (1 - 2*((double)n/(double)N));
    }

    // Inverse FFT
    for(n = 0; n < N; n++) {
        for(k = 0; k < N; k++) {
            x[k] += Y[n] * cexp(2*PI*I*k*n/N);
        }
    }

    // Output filtered signal
    for(n = 0; n < N; n++) {
        printf("%f\n", creal(x[n]));
    }

    return 0;
}