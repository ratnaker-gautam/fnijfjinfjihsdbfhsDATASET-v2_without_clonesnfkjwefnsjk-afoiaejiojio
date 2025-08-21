//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <fftw3.h>

#define SAMPLE_RATE 44100
#define DURATION 1.0
#define N (SAMPLE_RATE * DURATION)

// Function to generate a sine wave
void generate_sine_wave(double *samples, double frequency, int sample_rate, int num_samples) {
    for (int i = 0; i < num_samples; i++) {
        samples[i] = sin(2.0 * M_PI * frequency * i / sample_rate);
    }
}

// Function to display the magnitude spectrum
void display_magnitude_spectrum(double *magnitudes, int num_samples) {
    printf("Magnitude Spectrum:\n");
    for (int i = 0; i < num_samples; i++) {
        printf("%d: %.2f\n", i, magnitudes[i]);
    }
}

int main() {
    // Allocate memory for the time-domain signal
    double *time_domain_signal = (double *)malloc(sizeof(double) * N);
    if (!time_domain_signal) {
        fprintf(stderr, "Memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    // Generate a sine wave at 440Hz
    double frequency = 440.0; // A4 note
    generate_sine_wave(time_domain_signal, frequency, SAMPLE_RATE, N);

    // Allocate FFTW input/output arrays
    fftw_complex *fft_input = (fftw_complex *)fftw_malloc(sizeof(fftw_complex) * N);
    fftw_complex *fft_output = (fftw_complex *)fftw_malloc(sizeof(fftw_complex) * N);

    // Prepare the input for FFT
    for (int i = 0; i < N; i++) {
        fft_input[i][0] = time_domain_signal[i]; // Real part
        fft_input[i][1] = 0.0; // Imaginary part
    }

    // Create a plan for FFT
    fftw_plan plan = fftw_plan_dft_1d(N, fft_input, fft_output, FFTW_FORWARD, FFTW_ESTIMATE);

    // Execute the FFT
    fftw_execute(plan);

    // Compute the magnitude spectrum
    double *magnitudes = (double *)malloc(sizeof(double) * (N / 2));
    if (!magnitudes) {
        fprintf(stderr, "Memory allocation failed.\n");
        fftw_destroy_plan(plan);
        fftw_free(fft_input);
        fftw_free(fft_output);
        free(time_domain_signal);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < N / 2; i++) {
        magnitudes[i] = sqrt(fft_output[i][0] * fft_output[i][0] + fft_output[i][1] * fft_output[i][1]);
    }

    // Display the magnitude spectrum
    display_magnitude_spectrum(magnitudes, N / 2);

    // Cleanup
    fftw_destroy_plan(plan);
    fftw_free(fft_input);
    fftw_free(fft_output);
    free(time_domain_signal);
    free(magnitudes);

    return EXIT_SUCCESS;
}