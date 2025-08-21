//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define SAMPLE_RATE 1024 // Sample rate
#define PI 3.14159265358979323846

void computeFFT(complex double *X, int N) {
    if (N <= 1) return; // Base case

    // Divide: even and odd
    complex double *X_even = malloc(N/2 * sizeof(complex double));
    complex double *X_odd = malloc(N/2 * sizeof(complex double));
    
    for (int i = 0; i < N/2; i++) {
        X_even[i] = X[i*2]; // Even index
        X_odd[i] = X[i*2 + 1]; // Odd index
    }

    // Recursive FFT
    computeFFT(X_even, N/2);
    computeFFT(X_odd, N/2);

    // Conquer: combine results
    for (int k = 0; k < N/2; k++) {
        complex double t = cexp(-2.0 * I * PI * k / N) * X_odd[k];
        X[k] = X_even[k] + t;
        X[k + N/2] = X_even[k] - t;
    }

    free(X_even);
    free(X_odd);
}

void generateSignal(complex double *signal, int N) {
    for (int i = 0; i < N; i++) {
        signal[i] = sin(2 * PI * 50 * i / SAMPLE_RATE) + 
                    0.5 * sin(2 * PI * 120 * i / SAMPLE_RATE);
    }
}

void printMagnitude(complex double *X, int N) {
    printf("Frequency Magnitudes:\n");
    for (int i = 0; i < N; i++) {
        double magnitude = cabs(X[i]);
        printf("Frequency %d: %.5f\n", i, magnitude);
    }
}

int main() {
    int N = SAMPLE_RATE; // Number of samples
    complex double *signal = malloc(N * sizeof(complex double));
    complex double *X = malloc(N * sizeof(complex double));

    // Generate a sample signal
    generateSignal(signal, N);
    for (int i = 0; i < N; i++) {
        X[i] = signal[i]; // Copy signal to X
    }

    // Compute the FFT
    computeFFT(X, N);

    // Print the frequency magnitudes
    printMagnitude(X, N);

    // Cleanup
    free(signal);
    free(X);
    return 0;
}