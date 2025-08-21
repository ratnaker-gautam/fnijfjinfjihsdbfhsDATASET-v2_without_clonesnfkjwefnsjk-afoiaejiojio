//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024

// FIR filter coefficients
double fir_coeffs[N] = { 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0, 9.0, 8.0, 7.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0 };

// Function to apply FIR filter
void fir_filter(double *input, double *output, int len) {
    int i;
    for (i = 0; i < len; i++) {
        double sum = 0.0;
        int j;
        for (j = 0; j < N; j++) {
            sum += fir_coeffs[j] * input[i - j];
        }
        output[i] = sum;
    }
}

// Function to generate sine wave
void generate_sine_wave(double *signal, int len, double freq, double amp, double phase) {
    int i;
    for (i = 0; i < len; i++) {
        signal[i] = amp * sin(2.0 * M_PI * freq * i + phase);
    }
}

// Function to plot signal
void plot_signal(double *signal, int len) {
    int i;
    for (i = 0; i < len; i++) {
        printf("%.4f ", signal[i]);
    }
    printf("\n");
}

int main() {
    int i;
    double signal[N], filtered_signal[N];

    // Generate sine wave
    generate_sine_wave(signal, N, 100.0, 1.0, 0.0);

    // Apply FIR filter
    fir_filter(signal, filtered_signal, N);

    // Plot original and filtered signals
    printf("Original Signal:\n");
    plot_signal(signal, N);
    printf("Filtered Signal:\n");
    plot_signal(filtered_signal, N);

    return 0;
}