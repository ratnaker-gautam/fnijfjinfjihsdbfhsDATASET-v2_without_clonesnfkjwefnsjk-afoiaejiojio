//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// A complex sinusoid
typedef struct {
    double amplitude;
    double frequency;
    double phase;
} sinusoid_t;

// Generate a complex sinusoid
sinusoid_t generate_sinusoid(double amplitude, double frequency, double phase) {
    sinusoid_t sinusoid;
    sinusoid.amplitude = amplitude;
    sinusoid.frequency = frequency;
    sinusoid.phase = phase;
    return sinusoid;
}

// Compute the DFT of a complex signal
void dft(complex double *signal, int N, complex double *result) {
    for (int k = 0; k < N; k++) {
        result[k] = 0;
        for (int n = 0; n < N; n++) {
            result[k] += signal[n] * cexp(-2 * M_PI * k * n / N);
        }
    }
}

// Inverse DFT
void idft(complex double *result, int N, complex double *signal) {
    for (int n = 0; n < N; n++) {
        signal[n] = 0;
        for (int k = 0; k < N; k++) {
            signal[n] += result[k] * cexp(2 * M_PI * k * n / N) / N;
        }
    }
}

// Print a complex signal
void print_complex_signal(complex double *signal, int N) {
    for (int n = 0; n < N; n++) {
        printf("%f + %fi\n", creal(signal[n]), cimag(signal[n]));
    }
}

int main() {
    // Parameters
    int N = 1024; // Number of samples
    double fs = 1000; // Sampling frequency
    double f1 = 100; // Frequency of sinusoid 1
    double f2 = 200; // Frequency of sinusoid 2

    // Generate a complex sinusoid
    sinusoid_t sinusoid1 = generate_sinusoid(1, f1, 0);
    sinusoid_t sinusoid2 = generate_sinusoid(1, f2, 0);

    // Create a complex signal by summing the sinusoids
    complex double *signal = malloc(N * sizeof(complex double));
    for (int n = 0; n < N; n++) {
        signal[n] = cexp(2 * M_PI * f1 * n / fs) + cexp(2 * M_PI * f2 * n / fs);
    }

    // Compute the DFT of the signal
    complex double *dft_result = malloc(N * sizeof(complex double));
    dft(signal, N, dft_result);

    // Print the DFT result
    printf("DFT result:\n");
    print_complex_signal(dft_result, N);

    // Compute the IDFT of the DFT result
    complex double *idft_result = malloc(N * sizeof(complex double));
    idft(dft_result, N, idft_result);

    // Print the IDFT result
    printf("IDFT result:\n");
    print_complex_signal(idft_result, N);

    // Free memory
    free(signal);
    free(dft_result);
    free(idft_result);

    return 0;
}