//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <fftw3.h>

// Function to generate a complex sinusoid
static double complex generate_sinusoid(double freq, double amp, double sr, int n) {
    double complex s = amp * cexp(-2.0 * I * M_PI * freq * n / sr);
    return s;
}

// Function to generate a complex tone using FFTW
static void generate_tone(double freq, double amp, double sr, int n, fftw_complex *out) {
    // Create an FFTW plan
    fftw_plan plan = fftw_plan_dft_1d(n, out, out, FFTW_FORWARD, FFTW_ESTIMATE);

    // Generate the complex sinusoid
    double complex s = generate_sinusoid(freq, amp, sr, n);

    // Copy the complex sinusoid to the input of the FFTW plan
    out[0] = s;
    for (int i = 1; i < n / 2; i++) {
        out[i] = 0.0;
    }

    // Execute the FFTW plan
    fftw_execute(plan);

    // Destroy the FFTW plan
    fftw_destroy_plan(plan);
}

// Function to plot the magnitude spectrum of a complex signal
static void plot_magnitude_spectrum(fftw_complex *in, int n) {
    // Create an array to store the magnitude spectrum
    double *mag = malloc(n / 2 * sizeof(double));

    // Calculate the magnitude spectrum
    for (int i = 0; i < n / 2; i++) {
        mag[i] = sqrt(pow(creal(in[i]), 2) + pow(cimag(in[i]), 2));
    }

    // Plot the magnitude spectrum
    for (int i = 0; i < n / 2; i++) {
        printf("%d %f\n", i, mag[i]);
    }

    // Free the memory allocated for the magnitude spectrum
    free(mag);
}

int main() {
    // Set the sampling rate
    double sr = 44100.0;

    // Set the frequency of the tone
    double freq = 440.0;

    // Set the amplitude of the tone
    double amp = 0.5;

    // Set the number of samples
    int n = 1024;

    // Create an array to store the complex tone
    fftw_complex *out = malloc(n * sizeof(fftw_complex));

    // Generate the complex tone
    generate_tone(freq, amp, sr, n, out);

    // Plot the magnitude spectrum of the complex tone
    plot_magnitude_spectrum(out, n);

    // Free the memory allocated for the complex tone
    free(out);

    return 0;
}