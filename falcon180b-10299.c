//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 256 // number of samples
#define PI 3.14159265358979323846 // pi

int main() {
    double x[N]; // time domain signal
    double y[N]; // frequency domain signal
    double f[N]; // frequency spectrum
    double T = 1/44100.0; // sampling period
    double dt = 2*PI/N; // frequency resolution
    double omega[N]; // frequency vector
    int i,k;

    // generate a sine wave
    for (i=0; i<N; i++) {
        x[i] = sin(2*PI*100*i*T);
    }

    // perform FFT
    for (k=0; k<N; k++) {
        omega[k] = 2*PI*k*dt;
        for (i=0; i<N; i++) {
            y[i] = 0;
            for (int j=0; j<N; j++) {
                y[i] += x[j] * cos(omega[k]*i*T) - j*sin(omega[k]*i*T);
            }
        }
    }

    // compute frequency spectrum
    for (i=0; i<N; i++) {
        f[i] = sqrt(y[i]*y[i] + x[i]*x[i]);
    }

    // print results
    printf("Time domain signal:\n");
    for (i=0; i<N; i++) {
        printf("%f\n", x[i]);
    }

    printf("\nFrequency domain signal:\n");
    for (i=0; i<N; i++) {
        printf("%f\n", y[i]);
    }

    printf("\nFrequency spectrum:\n");
    for (i=0; i<N; i++) {
        printf("%f\n", f[i]);
    }

    return 0;
}