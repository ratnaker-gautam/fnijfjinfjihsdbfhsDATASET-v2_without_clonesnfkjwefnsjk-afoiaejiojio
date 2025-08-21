//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: multivariable
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Define the input signal
double input_signal[100];

// Define the filter coefficients
double filter_coefficients[10];

// Define the output signal
double output_signal[100];

// Function to generate the input signal
void generate_input_signal() {
  for (int i = 0; i < 100; i++) {
    input_signal[i] = sin(2 * M_PI * i / 100);
  }
}

// Function to generate the filter coefficients
void generate_filter_coefficients() {
  for (int i = 0; i < 10; i++) {
    filter_coefficients[i] = 1.0 / 10.0;
  }
}

// Function to perform the convolution
void convolve(double input[], double filter[], double output[], int input_length, int filter_length) {
  for (int i = 0; i < input_length + filter_length - 1; i++) {
    double sum = 0.0;
    for (int j = 0; j < filter_length; j++) {
      if (i - j >= 0) {
        sum += input[i - j] * filter[j];
      }
    }
    output[i] = sum;
  }
}

// Main function
int main() {
  // Generate the input signal
  generate_input_signal();

  // Generate the filter coefficients
  generate_filter_coefficients();

  // Perform the convolution
  convolve(input_signal, filter_coefficients, output_signal, 100, 10);

  // Print the output signal
  for (int i = 0; i < 100; i++) {
    printf("%f\n", output_signal[i]);
  }

  return 0;
}