//GPT-4o-mini DATASET v1.0 Category: Digital signal processing ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SIGNAL_LENGTH 100
#define FILTER_TAP_LENGTH 5

// FIR filter coefficients
double filter_coeffs[FILTER_TAP_LENGTH] = {0.2, 0.2, 0.2, 0.2, 0.2}; // Simple averaging filter

// Function to apply FIR filter
void apply_fir_filter(const double *input_signal, double *output_signal, int signal_length) {
    for (int n = 0; n < signal_length; n++) {
        output_signal[n] = 0.0; // Initialize output signal at n
        // Convolve input signal with filter coefficients
        for (int k = 0; k < FILTER_TAP_LENGTH; k++) {
            if (n - k >= 0) { // Ensure we don't go out of bounds
                output_signal[n] += filter_coeffs[k] * input_signal[n - k];
            }
        }
    }
}

int main() {
    // Sample input signal (a simple sinusoidal signal with some noise)
    double input_signal[SIGNAL_LENGTH];
    double output_signal[SIGNAL_LENGTH];

    // Generate a test signal: a sine wave with added noise
    for (int i = 0; i < SIGNAL_LENGTH; i++) {
        input_signal[i] = sin(2 * M_PI * 0.1 * i) + ((double)rand() / RAND_MAX - 0.5) * 0.5; // Add noise
    }

    // Print the original signal
    printf("Original Signal:\n");
    for (int i = 0; i < SIGNAL_LENGTH; i++) {
        printf("%f\n", input_signal[i]);
    }

    // Apply the FIR filter
    apply_fir_filter(input_signal, output_signal, SIGNAL_LENGTH);

    // Print the filtered signal
    printf("\nFiltered Signal:\n");
    for (int i = 0; i < SIGNAL_LENGTH; i++) {
        printf("%f\n", output_signal[i]);
    }

    return 0;
}