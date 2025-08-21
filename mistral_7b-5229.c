//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define PI M_PI
#define SAMPLE_RATE 8000
#define NUM_SAMPLES 1024
#define FREQ 100.0
#define DURATION 2.0
#define TWO_PI_FREQ (2 * PI * FREQ)

// Function to generate sine wave
complex double complex_sin(complex double omega, complex double t) {
    complex double output = sin(creal(t)) * I * cimag(omega) -
                             cos(creal(t)) * I * creal(omega);
    return output;
}

int main() {
    complex double *input, *output;
    size_t i;

    // Allocate memory for input and output arrays
    input = malloc(NUM_SAMPLES * sizeof(complex double));
    output = malloc(NUM_SAMPLES * sizeof(complex double));

    // Initialize input array with sine wave
    for (i = 0; i < NUM_SAMPLES; i++) {
        input[i] = complex_sin(I * TWO_PI_FREQ, I * (2 * PI * (DURATION / NUM_SAMPLES) * i / SAMPLE_RATE));
    }

    // Perform FFT to get frequency domain representation
    fft_r2c(input, output, NUM_SAMPLES);

    // Print magnitude spectrum
    printf("Magnitude Spectrum:\n");
    for (i = 0; i < NUM_SAMPLES / 2 + 1; i++) {
        printf("Frequency: %lf Hz, Magnitude: %lf\n", SAMPLE_RATE * i / NUM_SAMPLES, cabs(output[i]));
    }

    // Free allocated memory
    free(input);
    free(output);

    return 0;
}

// Helper function for FFT, converts real input to complex format
void fft_r2c(complex double *in, complex double *out, size_t n) {
    size_t i;
    complex double tmp;

    for (i = 0; i < n; i++) {
        if (i < n / 2) {
            tmp = in[2 * i];
            out[i] = tmp + in[i + n / 2];
            out[i + n / 2] = tmp - in[i + n / 2];
            out[i + n / 2] *= -I;
        }
    }
}