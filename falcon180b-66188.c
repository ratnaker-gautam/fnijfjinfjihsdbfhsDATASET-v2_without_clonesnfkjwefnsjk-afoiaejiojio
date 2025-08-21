//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1000
#define M 1000
#define PI 3.14159265358979323846

// Define signal
double signal[N];
double signal_fft[N];

// Define window function
double window[N];

// Initialize window function
void init_window(double *window, int n) {
    int i;
    for (i = 0; i < n; i++) {
        window[i] = 0.5 - 0.5 * cos(2 * PI * i / (n - 1));
    }
}

// Apply window function
void apply_window(double *signal, double *window, int n) {
    int i;
    for (i = 0; i < n; i++) {
        signal[i] *= window[i];
    }
}

// Compute FFT
void fft(double *signal, int n) {
    int i, j, k;
    double theta;
    complex double *signal_c = (complex double *) malloc(n * sizeof(complex double));
    for (i = 0; i < n; i++) {
        signal_c[i] = signal[i];
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            theta = 2 * PI * i * j / n;
            signal_c[j] = signal_c[j] + signal_c[i] * cexp(I * theta);
        }
    }
    for (i = 0; i < n; i++) {
        signal_fft[i] = creal(signal_c[i]) / n;
    }
    free(signal_c);
}

// Main function
int main() {
    int i;
    double frequency, amplitude;
    double *signal_c;

    // Initialize signal
    for (i = 0; i < N; i++) {
        signal[i] = 0;
    }

    // Add sine wave
    frequency = 1000;
    amplitude = 1;
    signal[0] = amplitude * sin(2 * PI * frequency * 0 / (N * 2));
    signal[N / 2] = amplitude * sin(2 * PI * frequency * N / (N * 2));

    // Add noise
    for (i = 1; i < N / 2; i++) {
        signal[i] = rand() % 100;
    }

    // Apply window function
    init_window(window, N);
    apply_window(signal, window, N);

    // Compute FFT
    fft(signal, N);

    // Print results
    printf("Signal:\n");
    for (i = 0; i < N; i++) {
        printf("%lf ", signal[i]);
    }
    printf("\n");

    printf("FFT:\n");
    for (i = 0; i < N; i++) {
        printf("%lf ", signal_fft[i]);
    }
    printf("\n");

    return 0;
}