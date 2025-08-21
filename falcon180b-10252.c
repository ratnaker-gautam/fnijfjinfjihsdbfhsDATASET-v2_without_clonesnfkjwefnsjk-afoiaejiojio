//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define N 1000
#define fs 1000
#define fc 50
#define Ts 1/fs

// Function to generate a sine wave
void gen_sine(double* signal, int n) {
    double t = 0;
    for(int i=0; i<n; i++) {
        signal[i] = sin(2*PI*fc*t);
        t += Ts;
    }
}

// Function to apply a low-pass filter
void low_pass(double* signal, int n, double cutoff) {
    double a = 2*cutoff*Ts;
    double b = 1 - a;
    double y[n];
    y[0] = signal[0];
    for(int i=1; i<n; i++) {
        y[i] = a*y[i-1] + b*signal[i];
    }
    for(int i=0; i<n; i++) {
        signal[i] = y[i];
    }
}

// Function to apply a high-pass filter
void high_pass(double* signal, int n, double cutoff) {
    double a = 1 - 2*cutoff*Ts;
    double b = 2*cutoff*Ts;
    double y[n];
    y[0] = signal[0];
    for(int i=1; i<n; i++) {
        y[i] = a*y[i-1] + b*signal[i];
    }
    for(int i=0; i<n; i++) {
        signal[i] = y[i];
    }
}

int main() {
    double signal[N];
    gen_sine(signal, N);

    double cutoff = 20;
    low_pass(signal, N, cutoff);

    high_pass(signal, N, cutoff);

    FILE* fp = fopen("signal.txt", "w");
    for(int i=0; i<N; i++) {
        fprintf(fp, "%lf\n", signal[i]);
    }
    fclose(fp);

    return 0;
}