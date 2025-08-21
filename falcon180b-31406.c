//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the size of the input signal and the sampling frequency
#define N 256
#define fs 44100

// Define the time vector
double t[N];

// Define the input signal
double x[N];

// Define the output signal
double y[N];

// Define the window function
double window(double t) {
    return 0.5*(1 - cos(2*M_PI*t/N));
}

// Define the Fourier transform
void fourier(double x[N], double y[N]) {
    for (int n = 0; n < N; n++) {
        y[n] = 0;
        for (int k = 0; k < N; k++) {
            y[n] += x[k] * window(k) * cos(2*M_PI*n*k/N);
        }
    }
}

// Define the main function
int main() {
    // Initialize the time vector
    for (int n = 0; n < N; n++) {
        t[n] = (double)n/fs;
    }

    // Initialize the input signal
    for (int n = 0; n < N; n++) {
        x[n] = sin(2*M_PI*50*t[n]) + sin(2*M_PI*120*t[n]);
    }

    // Compute the Fourier transform
    fourier(x, y);

    // Print the results
    for (int n = 0; n < N/2; n++) {
        printf("%d %f %f\n", n, t[n], y[n]);
    }

    return 0;
}