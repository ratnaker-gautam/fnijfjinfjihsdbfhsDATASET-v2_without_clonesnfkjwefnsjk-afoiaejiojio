//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>

// Define the complex data type
typedef struct {
    double real;
    double imag;
} complex_t;

// Define the filter coefficients
#define NUM_COEFFS 5
double coeffs[NUM_COEFFS] = {0.1, 0.2, 0.3, 0.4, 0.5};

// Define the input signal
#define NUM_SAMPLES 100
double input[NUM_SAMPLES];

// Define the output signal
double output[NUM_SAMPLES];

// Function to generate the input signal
void generate_input_signal(void) {
    for (int i = 0; i < NUM_SAMPLES; i++) {
        input[i] = sin(2 * M_PI * i / 10);
    }
}

// Function to apply the filter to the input signal
void apply_filter(void) {
    for (int i = 0; i < NUM_SAMPLES; i++) {
        // Calculate the convolution sum
        double sum = 0;
        for (int j = 0; j < NUM_COEFFS; j++) {
            sum += coeffs[j] * input[i - j];
        }

        // Store the output sample
        output[i] = sum;
    }
}

// Function to print the output signal
void print_output_signal(void) {
    for (int i = 0; i < NUM_SAMPLES; i++) {
        printf("%f\n", output[i]);
    }
}

// Main function
int main(void) {
    // Generate the input signal
    generate_input_signal();

    // Apply the filter to the input signal
    apply_filter();

    // Print the output signal
    print_output_signal();

    return 0;
}