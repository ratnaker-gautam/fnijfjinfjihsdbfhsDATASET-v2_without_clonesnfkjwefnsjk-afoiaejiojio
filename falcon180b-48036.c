//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 256 // number of samples
#define Fs 44100 // sampling frequency
#define T 1.0/Fs // sampling period
#define PI 3.14159265358979323846 // pi

// function to generate a sine wave
void sine_wave(double freq, double t, double *y) {
    double phase = 0;
    for (int n=0; n<N; n++) {
        double x = n*T;
        phase += freq*x;
        *y++ = sin(phase);
    }
}

// function to apply a low-pass filter
void low_pass_filter(double *x, double *y, double cutoff) {
    double b = 2.0*cutoff*T;
    double a = 1.0 - b;
    for (int n=0; n<N; n++) {
        double sum = 0.0;
        for (int k=-1; k<=1; k++) {
            sum += x[n+k]*y[k];
        }
        *y++ = sum*a + x[n]*b;
    }
}

// main function
int main() {
    double freq = 440.0; // frequency of the sine wave
    double cutoff = 8000.0; // cutoff frequency of the low-pass filter
    double *x = (double*)malloc(N*sizeof(double));
    double *y = (double*)malloc(N*sizeof(double));
    double *x_filtered = (double*)malloc(N*sizeof(double));
    double *y_filtered = (double*)malloc(N*sizeof(double));

    // generate a sine wave
    sine_wave(freq, 0.0, x);

    // apply a low-pass filter
    low_pass_filter(x, y, cutoff);

    // plot the original and filtered signals
    printf("Original signal:\n");
    for (int n=0; n<N; n++) {
        printf("%f\n", x[n]);
    }
    printf("\n");
    printf("Filtered signal:\n");
    for (int n=0; n<N; n++) {
        printf("%f\n", y[n]);
    }
    printf("\n");

    // free memory
    free(x);
    free(y);
    free(x_filtered);
    free(y_filtered);

    return 0;
}