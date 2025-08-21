//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // Number of samples
#define PI 3.14159265358979323846

// Signal to be processed
double x[N] = {0};

// Impulse response of a low-pass filter
double h[N] = {0};

// Initialize the impulse response of the filter
void init_filter() {
    for (int i = 0; i < N; i++) {
        h[i] = 1.0 / (1.0 + (double)i / N);
    }
}

// Convolve the signal with the filter
void convolve(double* x, double* h, double* y, int n) {
    for (int i = 0; i < n; i++) {
        y[i] = 0;
        for (int j = 0; j < n; j++) {
            y[i] += x[i - j] * h[j];
        }
    }
}

// Generate a sine wave
void generate_sine_wave(double* x, int n) {
    for (int i = 0; i < n; i++) {
        x[i] = sin(2 * PI * i / (double)n);
    }
}

// Plot the signal and the filtered signal
void plot_signals(double* x, double* y, int n) {
    FILE* fp;
    fp = fopen("signal.dat", "w");
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%f\n", x[i]);
        fprintf(fp, "%f\n", y[i]);
    }
    fclose(fp);
}

int main() {
    init_filter();
    generate_sine_wave(x, N);
    convolve(x, h, x, N);
    plot_signals(x, x, N);
    return 0;
}