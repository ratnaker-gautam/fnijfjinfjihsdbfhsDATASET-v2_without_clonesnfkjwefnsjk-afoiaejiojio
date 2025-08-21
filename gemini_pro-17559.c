//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: introspective
// A contemplative DSP odyssey

#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>

// Define the signal parameters
#define SAMPLE_RATE 44100
#define NUM_SAMPLES 1024
#define FREQ_LOW 100
#define FREQ_HIGH 1000

// Generate a complex sinusoid
complex float* generate_signal(float freq, int num_samples) {
    complex float* signal = (complex float*)malloc(num_samples * sizeof(complex float));
    for (int i = 0; i < num_samples; i++) {
        signal[i] = cexp(2 * M_PI * I * freq * i / SAMPLE_RATE);
    }
    return signal;
}

// Apply a moving average filter
complex float* moving_average_filter(complex float* signal, int num_samples, int window_size) {
    complex float* filtered_signal = (complex float*)malloc(num_samples * sizeof(complex float));
    for (int i = 0; i < num_samples; i++) {
        complex float sum = 0;
        for (int j = 0; j < window_size; j++) {
            if (i - j >= 0) {
                sum += signal[i - j];
            }
        }
        filtered_signal[i] = sum / window_size;
    }
    return filtered_signal;
}

// Compute the power spectrum
float* power_spectrum(complex float* signal, int num_samples) {
    float* spectrum = (float*)malloc(num_samples / 2 * sizeof(float));
    for (int i = 0; i < num_samples / 2; i++) {
        spectrum[i] = cabs(signal[i]);
    }
    return spectrum;
}

// Plot the results
void plot_results(float* data, int num_points, const char* title) {
    // Imagine a beautiful and insightful visualization here...
    printf("%s:\n", title);
    for (int i = 0; i < num_points; i++) {
        printf("%f ", data[i]);
    }
    printf("\n");
}

// Introspect on the signal processing journey
void reflect_on_journey() {
    printf("Through the DSP labyrinth, we've traversed,\n");
    printf("From signals pure to echoes concave.\n");
    printf("Filters smoothed, spectra revealed,\n");
    printf("A symphony of sound, to our ears unsealed.\n");
}

// Main function
int main() {
    // Ponder upon the nature of sound and embark on a DSP adventure
    printf("Behold, a DSP tapestry we shall weave,\n");
    printf("With signals and filters, a sonic eve.\n");

    // Generate the original signal
    complex float* original_signal = generate_signal(FREQ_LOW, NUM_SAMPLES);
    printf("Original signal: ");
    for (int i = 0; i < 10; i++) {
        printf("%f ", creal(original_signal[i]));
    }
    printf("\n");

    // Apply the moving average filter
    complex float* filtered_signal = moving_average_filter(original_signal, NUM_SAMPLES, 10);
    printf("Filtered signal: ");
    for (int i = 0; i < 10; i++) {
        printf("%f ", creal(filtered_signal[i]));
    }
    printf("\n");

    // Compute the power spectrum
    float* spectrum = power_spectrum(filtered_signal, NUM_SAMPLES);
    printf("Power spectrum: ");
    for (int i = 0; i < 10; i++) {
        printf("%f ", spectrum[i]);
    }
    printf("\n");

    // Plot the results
    plot_results(original_signal, NUM_SAMPLES, "Original Signal");
    plot_results(filtered_signal, NUM_SAMPLES, "Filtered Signal");
    plot_results(spectrum, NUM_SAMPLES / 2, "Power Spectrum");

    // Reflect on the DSP journey
    reflect_on_journey();

    return 0;
}