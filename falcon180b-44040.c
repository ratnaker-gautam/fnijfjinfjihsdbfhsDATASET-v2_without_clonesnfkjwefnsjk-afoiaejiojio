//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // number of samples
#define PI 3.14159265358979323846 // value of pi
#define FS 44100 // sampling frequency in Hz

void fir_filter(float *x, float *h, float *y) {
    int i, j, k;
    float sum = 0;

    for (i=0; i<N; i++) {
        sum = 0;
        for (j=0; j<N; j++) {
            sum += x[i-j] * h[j]; // convolution
        }
        y[i] = sum;
    }
}

void main() {
    float x[N], y[N]; // input and output arrays
    float h[N]; // filter coefficients

    // generate input signal
    for (int i=0; i<N; i++) {
        x[i] = sin(2*PI*10*i/FS); // 10 Hz sine wave
    }

    // generate filter coefficients
    for (int i=0; i<N; i++) {
        h[i] = 0.1; // low-pass filter
    }

    // apply filter
    fir_filter(x, h, y);

    // print results
    printf("Input signal:\n");
    for (int i=0; i<N; i++) {
        printf("%f ", x[i]);
    }
    printf("\n");

    printf("Output signal:\n");
    for (int i=0; i<N; i++) {
        printf("%f ", y[i]);
    }
    printf("\n");
}