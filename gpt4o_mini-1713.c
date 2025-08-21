//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define SAMPLING_RATE 1024
#define SIGNAL_FREQUENCY 50
#define NUM_SAMPLES 1024

void generate_signal(double *signal) {
    for (int i = 0; i < NUM_SAMPLES; i++) {
        // Generating a sine wave
        signal[i] = sin(2.0 * M_PI * SIGNAL_FREQUENCY * i / SAMPLING_RATE);
    }
}

void fft(complex double *x, int N) {
    if (N <= 1) return; 

    // Divide
    complex double *even = (complex double*)malloc(N/2 * sizeof(complex double));
    complex double *odd = (complex double*)malloc(N/2 * sizeof(complex double));
    
    for (int k = 0; k < N/2; k++) {
        even[k] = x[k*2];  // even indexed
        odd[k] = x[k*2 + 1]; // odd indexed
    }

    // Conquer
    fft(even, N/2);
    fft(odd, N/2);

    // Combine
    for (int k = 0; k < N/2; k++) {
        complex double t = cexp(-2.0 * I * M_PI * k / N) * odd[k];
        x[k] = even[k] + t; // output for even part
        x[k + N/2] = even[k] - t; // output for odd part
    }

    free(even);
    free(odd);
}

void print_fft(complex double *fft_result) {
    printf("FFT Result (Magnitude):\n");
    for (int i = 0; i < NUM_SAMPLES; i++) {
        double magnitude = cabs(fft_result[i]);
        printf("%d: %lf\n", i, magnitude);
    }
}

int main() {
    double *signal = (double*)malloc(NUM_SAMPLES * sizeof(double));
    complex double *fft_result = (complex double*)malloc(NUM_SAMPLES * sizeof(complex double));

    if (signal == NULL || fft_result == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    generate_signal(signal);
    
    // Copy signal to complex array for FFT
    for (int i = 0; i < NUM_SAMPLES; i++) {
        fft_result[i] = signal[i] + 0.0 * I; // Real part + Imaginary part
    }
    
    fft(fft_result, NUM_SAMPLES);
    print_fft(fft_result);

    free(signal);
    free(fft_result);
    
    return EXIT_SUCCESS;
}