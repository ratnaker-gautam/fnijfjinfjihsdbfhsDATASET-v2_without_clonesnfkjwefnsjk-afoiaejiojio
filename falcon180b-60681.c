//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define PI 3.14159265358979323846

int main() {
    double x[N], y[N], h[N];
    int i, n;

    // Generate signal
    for (i = 0; i < N; i++) {
        x[i] = sin(2.0*PI*i/N);
    }

    // Compute hamming window
    for (i = 0; i < N; i++) {
        h[i] = 0.54 - 0.46*cos(2.0*PI*i/N);
    }

    // Multiply signal with window
    for (i = 0; i < N; i++) {
        x[i] *= h[i];
    }

    // Compute FFT
    for (n = 1; n < N; n *= 2) {
        for (i = 0; i < N; i += 2*n) {
            double theta = PI/n;
            double w = cos(theta) - 1.0i*sin(theta);
            double u = x[i] + x[i+n];
            double v = x[i] - x[i+n];
            x[i] = u + w*v;
            x[i+n] = u - w*v;
        }
    }

    // Compute power spectrum
    for (i = 0; i < N/2; i++) {
        y[i] = sqrt(x[i]*x[i] + x[N-i]*x[N-i]);
    }

    // Plot power spectrum
    printf("Frequency (Hz) Power\n");
    for (i = 0; i < N/2; i++) {
        printf("%f %f\n", i*N/(2.0*PI), y[i]);
    }

    return 0;
}