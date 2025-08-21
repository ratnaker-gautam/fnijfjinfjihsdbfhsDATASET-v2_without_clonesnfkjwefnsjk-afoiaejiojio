//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define N 1000 // number of samples

// function prototypes
void generateSignal(double* signal, int n);
void applyFilter(double* signal, int n, double* filter, int m);

int main() {
    double signal[N], filter[N];
    int i, j;

    // generate signal
    generateSignal(signal, N);

    // apply filter
    applyFilter(signal, N, filter, N);

    // print filtered signal
    for(i=0; i<N; i++) {
        printf("%f\n", signal[i]);
    }

    return 0;
}

// generate a sinusoidal signal with frequency 100 Hz
void generateSignal(double* signal, int n) {
    int i;
    double t = 0;
    for(i=0; i<n; i++) {
        signal[i] = sin(2*PI*100*t);
        t += 1/1000; // increase time by 1 ms
    }
}

// apply a low-pass filter with cutoff frequency 50 Hz
void applyFilter(double* signal, int n, double* filter, int m) {
    int i, j;
    double sum = 0;

    // initialize filter coefficients
    for(i=0; i<m; i++) {
        filter[i] = 0;
    }
    filter[0] = 1;

    // apply filter
    for(i=0; i<n; i++) {
        sum = 0;
        for(j=0; j<m; j++) {
            sum += signal[i-j] * filter[j];
        }
        signal[i] = sum;
    }
}