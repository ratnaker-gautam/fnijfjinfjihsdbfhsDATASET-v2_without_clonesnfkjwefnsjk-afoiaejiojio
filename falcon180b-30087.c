//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the signal
#define N 1000 // Length of signal
#define fs 10000 // Sampling frequency
double x[N] = {0};
double t[N] = {0};

// Function to generate signal
void signal(int n) {
    if(n == N) {
        return;
    }
    // Generate signal
    x[n] = sin(2*M_PI*n/10);
    t[n] = (double)n/fs;
    // Recursive call
    signal(n+1);
}

// Function to perform FFT
void fft(double x[], int n) {
    if(n == 1) {
        return;
    }
    // Recursive call
    fft(x, n/2);
    // Perform FFT
    for(int i=0; i<n/2; i++) {
        double even = x[2*i];
        double odd = x[2*i+1];
        x[2*i] = even + odd;
        x[2*i+1] = even - odd;
    }
}

// Function to plot signal
void plot(double x[], int n) {
    for(int i=0; i<n; i++) {
        printf("%f %f\n", x[i], t[i]);
    }
}

int main() {
    // Generate signal
    signal(0);
    // Perform FFT
    fft(x, N);
    // Plot signal
    plot(x, N);
    return 0;
}