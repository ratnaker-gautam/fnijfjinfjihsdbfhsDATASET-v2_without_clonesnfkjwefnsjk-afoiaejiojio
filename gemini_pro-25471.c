//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// Define the complex data type
typedef struct {
  double real;
  double imag;
} complex_t;

// Define the filter coefficients
#define N_COEFFS 5
double coeffs[N_COEFFS] = {0.1, 0.2, 0.3, 0.4, 0.5};

// Define the input signal
#define N_SAMPLES 100
double input_signal[N_SAMPLES];

// Define the output signal
double output_signal[N_SAMPLES];

// Function to generate the input signal
void generate_input_signal() {
  for (int i = 0; i < N_SAMPLES; i++) {
    input_signal[i] = sin(2 * M_PI * i / 100);
  }
}

// Function to apply the filter to the input signal
void apply_filter() {
  for (int i = 0; i < N_SAMPLES; i++) {
    // Calculate the output sample
    output_signal[i] = 0;
    for (int j = 0; j < N_COEFFS; j++) {
      output_signal[i] += coeffs[j] * input_signal[i - j];
    }
  }
}

// Function to print the output signal
void print_output_signal() {
  for (int i = 0; i < N_SAMPLES; i++) {
    printf("%f\n", output_signal[i]);
  }
}

// Main function
int main() {
  // Generate the input signal
  generate_input_signal();

  // Apply the filter to the input signal
  apply_filter();

  // Print the output signal
  print_output_signal();

  return 0;
}