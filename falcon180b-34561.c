//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000

int main(void) {
    double x[N], y[N], z[N];
    int i, j;

    // Initialize the input signal
    for(i=0; i<N; i++) {
        x[i] = sin(2*M_PI*i/N);
    }

    // Perform the FFT on the input signal
    fft(x, N);

    // Print the magnitude of the FFT
    for(i=0; i<N/2; i++) {
        printf("%d: %f\n", i, x[i]);
    }

    return 0;
}

void fft(double x[], int n) {
    int i, j, k, l;
    double w;

    if(n == 1) {
        return;
    }

    // Decimation in time
    for(i=0; i<n/2; i++) {
        for(j=0; j<n/2; j++) {
            w = -2*M_PI*i*j/n;
            x[i*n/2+j] = x[i*n/2+j] + x[i*n/2+j+n/2];
            x[i*n/2+j+n/2] = x[i*n/2+j+n/2] - x[i*n/2+j];
        }
    }

    // Recursive call for FFT
    for(i=0; i<n/2; i++) {
        for(j=0; j<n/2; j++) {
            w = -2*M_PI*i*j/n;
            x[i*n/2+j] = x[i*n/2+j] + x[i*n/2+j+n/2];
            x[i*n/2+j+n/2] = x[i*n/2+j+n/2] - x[i*n/2+j];
        }
    }

    // Recursive call for FFT
    for(i=0; i<n/2; i++) {
        for(j=0; j<n/2; j++) {
            w = -2*M_PI*i*j/n;
            x[i*n/2+j] = x[i*n/2+j] + x[i*n/2+j+n/2];
            x[i*n/2+j+n/2] = x[i*n/2+j+n/2] - x[i*n/2+j];
        }
    }
}