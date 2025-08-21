//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // number of samples
#define F_SAMPLING 44100 // sampling frequency in Hz
#define F_CUTOFF 1000 // cutoff frequency in Hz
#define PI 3.14159265358979323846

void lowpass(double *x, double *y, int n) {
    double alpha = 2 * PI * F_CUTOFF / F_SAMPLING; // cutoff frequency
    double beta = 1 - alpha;
    double b0 = alpha;
    double b1 = -2 * alpha;
    double b2 = alpha;
    double a0 = 1;
    double a1 = -2 * beta;
    double a2 = beta;

    y[0] = x[0];
    y[n-1] = x[n-1];

    for (int i = 1; i < n-1; i++) {
        double x_n = x[i];
        double y_n = (b0 * x_n + b1 * x[i-1] + b2 * x[i+1]) / (a0 * x_n + a1 * x[i-1] + a2 * x[i+1]);
        y[i] = y_n;
    }
}

int main() {
    double x[N]; // input signal
    double y[N]; // output signal

    // generate input signal
    for (int i = 0; i < N; i++) {
        x[i] = sin(2 * PI * 440 * i / F_SAMPLING) + 0.1 * sin(2 * PI * 880 * i / F_SAMPLING);
    }

    // apply lowpass filter
    lowpass(x, y, N);

    // save output signal to file
    FILE *f = fopen("output.dat", "w");
    for (int i = 0; i < N; i++) {
        fprintf(f, "%f\n", y[i]);
    }
    fclose(f);

    return 0;
}