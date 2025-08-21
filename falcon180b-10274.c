//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Sherlock Holmes
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

// Define the number of samples
#define N 1024

// Define the sampling frequency
#define Fs 44100

// Define the frequency of the signal
#define f 1000

// Define the time duration of the signal
#define T 1

// Define the time step
#define dt (1.0/Fs)

// Define the time vector
double t[N];

// Define the signal vector
double x[N];

// Define the frequency vector
double fvec[N/2];

// Define the DFT of the signal
double X[N/2];

// Define the window function
double window(double t) {
    if (t >= 0 && t <= T) {
        return 1.0;
    } else {
        return 0.0;
    }
}

// Define the main function
int main() {
    // Initialize the time vector
    for (int n=0; n<N; n++) {
        t[n] = (double)n*dt;
    }

    // Initialize the signal vector
    for (int n=0; n<N; n++) {
        x[n] = sin(2*M_PI*f*(t[n])/Fs);
    }

    // Apply the window function
    for (int n=0; n<N; n++) {
        x[n] *= window(t[n]);
    }

    // Compute the DFT of the signal
    for (int n=0; n<N/2; n++) {
        X[n] = 0.0;
        for (int k=0; k<N; k++) {
            X[n] += x[k]*cos(2*M_PI*n*k/N);
        }
        X[n] /= N;
    }

    // Print the frequency vector
    for (int n=0; n<N/2; n++) {
        printf("%.3f ", fvec[n]);
    }

    // Print the magnitude spectrum
    for (int n=0; n<N/2; n++) {
        printf("%.3f ", sqrt(X[n]*X[n] + X[N-n]*X[N-n]));
    }

    return 0;
}