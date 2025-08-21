//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 256 // number of samples in signal
#define Fs 1000 // sampling frequency in Hz
#define T (1.0/Fs) // sampling period in seconds
#define PI 3.14159265358979323846 // value of pi
#define TWO_PI (2.0*PI) // value of 2*pi

void generate_signal(double* x) {
    int i;
    for(i=0; i<N; i++) {
        // generate a 100 Hz sine wave with amplitude 1
        x[i] = sin(TWO_PI*100*i/Fs);
    }
}

void apply_filter(double* x, double* h, double* y) {
    int i;
    double sum = 0.0;
    for(i=0; i<N; i++) {
        // apply a low-pass filter with cutoff frequency 50 Hz
        double w = TWO_PI*50*i/Fs;
        sum += x[i]*exp(-1.0*w*T);
    }
    y[0] = sum;
}

int main() {
    double x[N], h[N], y[N];
    int i;

    // generate signal
    generate_signal(x);

    // apply filter
    h[0] = 1.0;
    for(i=1; i<N; i++) {
        h[i] = 0.0;
    }
    apply_filter(x, h, y);

    // print results
    printf("Original signal:\n");
    for(i=0; i<N; i++) {
        printf("%f ", x[i]);
    }
    printf("\n");

    printf("Filtered signal:\n");
    for(i=0; i<N; i++) {
        printf("%f ", y[i]);
    }
    printf("\n");

    return 0;
}