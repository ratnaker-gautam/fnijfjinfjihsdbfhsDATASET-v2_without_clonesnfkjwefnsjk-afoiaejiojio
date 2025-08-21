//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 256 // Length of signal
#define fs 44100 // Sampling frequency
#define fc 1000 // Frequency of interest
#define T 1/fs // Sampling period
#define dt T/N // Time step
#define PI 3.14159265358979323846 // Pi

int main() {
    double t[N]; // Time vector
    double x[N]; // Signal vector
    double y[N]; // Filtered signal vector
    double h[N]; // Filter coefficients
    int i;

    // Generate signal
    for (i = 0; i < N; i++) {
        t[i] = i*dt;
        x[i] = sin(2*PI*fc*t[i]) + 0.5*sin(4*PI*fc*t[i]);
    }

    // Design low-pass filter
    for (i = 0; i < N; i++) {
        h[i] = 0.5*(1-cos(2*PI*fc*i*dt));
    }

    // Apply filter
    for (i = 0; i < N; i++) {
        y[i] = 0;
        for (int j = 0; j < N; j++) {
            y[i] += h[j]*x[i-j];
        }
    }

    // Plot results
    printf("Time (s) Signal\n");
    for (i = 0; i < N; i++) {
        printf("%f %f\n", t[i], x[i]);
    }

    printf("\n");

    printf("Time (s) Filtered Signal\n");
    for (i = 0; i < N; i++) {
        printf("%f %f\n", t[i], y[i]);
    }

    return 0;
}