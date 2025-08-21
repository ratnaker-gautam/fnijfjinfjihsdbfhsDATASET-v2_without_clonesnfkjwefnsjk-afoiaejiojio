//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: distributed
#include <stdio.h>
#include <stdlib.h>

// Structure to store the coefficients of a filter
struct FilterCoeffs {
    float a1, a2, b1, b2;
};

// Function to initialize the filter coefficients
void initFilterCoeffs(struct FilterCoeffs *coeffs, float a1, float a2, float b1, float b2) {
    coeffs->a1 = a1;
    coeffs->a2 = a2;
    coeffs->b1 = b1;
    coeffs->b2 = b2;
}

// Function to apply the filter to a signal
void applyFilter(struct FilterCoeffs *coeffs, float *signal, int n) {
    float output[n];

    // Initialize the output signal
    for (int i = 0; i < n; i++) {
        output[i] = 0;
    }

    // Apply the filter
    for (int i = 2; i < n; i++) {
        output[i] = coeffs->a1 * output[i - 1] + coeffs->a2 * output[i - 2] + coeffs->b1 * signal[i - 1] + coeffs->b2 * signal[i - 2];
    }

    // Copy the output signal back to the input signal
    for (int i = 0; i < n; i++) {
        signal[i] = output[i];
    }
}

// Function to test the filter
void testFilter() {
    // Create a signal
    float signal[] = {1, 2, 3, 4, 5};
    int n = sizeof(signal) / sizeof(signal[0]);

    // Create a filter
    struct FilterCoeffs coeffs;
    initFilterCoeffs(&coeffs, 0.5, 0.25, 1, 0.5);

    // Apply the filter to the signal
    applyFilter(&coeffs, signal, n);

    // Print the filtered signal
    for (int i = 0; i < n; i++) {
        printf("%f\n", signal[i]);
    }
}

int main() {
    testFilter();

    return 0;
}