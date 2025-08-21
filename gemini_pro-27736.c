//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: decentralized
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <fftw3.h>

// Global variables
int N = 1024;
fftw_complex *in, *out;
fftw_plan plan;

// Function to initialize the FFTW plan
void init() {
    // Allocate memory for the input and output arrays
    in = fftw_malloc(sizeof(fftw_complex) * N);
    out = fftw_malloc(sizeof(fftw_complex) * N);

    // Create the FFTW plan
    plan = fftw_plan_dft_1d(N, in, out, FFTW_FORWARD, FFTW_ESTIMATE);
}

// Function to destroy the FFTW plan
void cleanup() {
    // Destroy the FFTW plan
    fftw_destroy_plan(plan);

    // Free the memory allocated for the input and output arrays
    fftw_free(in);
    fftw_free(out);
}

// Function to perform the FFT
void fft(double *input, double *output) {
    // Copy the input data to the input array
    for (int i = 0; i < N; i++) {
        in[i][0] = input[i];
        in[i][1] = 0;
    }

    // Execute the FFT plan
    fftw_execute(plan);

    // Copy the output data from the output array
    for (int i = 0; i < N; i++) {
        output[i] = sqrt(out[i][0] * out[i][0] + out[i][1] * out[i][1]);
    }
}

// Main function
int main() {
    // Initialize the FFTW plan
    init();

    // Generate a random input signal
    double input[N];
    for (int i = 0; i < N; i++) {
        input[i] = rand() / (double) RAND_MAX;
    }

    // Perform the FFT on the input signal
    double output[N];
    fft(input, output);

    // Print the magnitude of the FFT output
    for (int i = 0; i < N; i++) {
        printf("%f\n", output[i]);
    }

    // Destroy the FFTW plan
    cleanup();

    return 0;
}