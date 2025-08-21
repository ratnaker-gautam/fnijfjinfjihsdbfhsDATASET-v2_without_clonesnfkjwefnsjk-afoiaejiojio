//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// A complex-valued digital filter
typedef struct {
    double *taps;
    int num_taps;
} filter_t;

// Create a new filter with the given taps
filter_t *filter_create(double *taps, int num_taps) {
    filter_t *filter = malloc(sizeof(filter_t));
    filter->taps = taps;
    filter->num_taps = num_taps;
    return filter;
}

// Destroy the given filter
void filter_destroy(filter_t *filter) {
    free(filter->taps);
    free(filter);
}

// Apply the given filter to the input signal
void filter_apply(filter_t *filter, complex double *input, complex double *output, int num_samples) {
    for (int i = 0; i < num_samples; i++) {
        complex double sum = 0;
        for (int j = 0; j < filter->num_taps; j++) {
            sum += filter->taps[j] * input[i - j];
        }
        output[i] = sum;
    }
}

// Generate a test signal
void generate_test_signal(complex double *signal, int num_samples) {
    for (int i = 0; i < num_samples; i++) {
        signal[i] = exp(2 * M_PI * I * i / 100);
    }
}

// Print the given signal
void print_signal(complex double *signal, int num_samples) {
    for (int i = 0; i < num_samples; i++) {
        printf("%f + %fi\n", creal(signal[i]), cimag(signal[i]));
    }
}

int main() {
    // Create a test signal
    int num_samples = 1000;
    complex double *signal = malloc(num_samples * sizeof(complex double));
    generate_test_signal(signal, num_samples);

    // Create a filter
    double taps[] = {0.1, 0.2, 0.3, 0.4, 0.5};
    int num_taps = 5;
    filter_t *filter = filter_create(taps, num_taps);

    // Apply the filter to the signal
    complex double *output = malloc(num_samples * sizeof(complex double));
    filter_apply(filter, signal, output, num_samples);

    // Print the output signal
    print_signal(output, num_samples);

    // Destroy the filter and signal
    filter_destroy(filter);
    free(signal);
    free(output);

    return 0;
}