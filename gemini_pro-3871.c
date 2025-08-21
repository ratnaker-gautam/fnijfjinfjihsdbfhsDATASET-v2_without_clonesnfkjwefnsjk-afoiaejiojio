//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the input signal
#define INPUT_SIZE 1024
double input_signal[INPUT_SIZE];

// Define the filter coefficients
#define FILTER_SIZE 32
double filter_coefficients[FILTER_SIZE];

// Define the output signal
#define OUTPUT_SIZE (INPUT_SIZE + FILTER_SIZE - 1)
double output_signal[OUTPUT_SIZE];

// Define the convolution function
void convolve(double *input, int input_size, double *filter, int filter_size, double *output) {
  for (int i = 0; i < OUTPUT_SIZE; i++) {
    output[i] = 0;
    for (int j = 0; j < filter_size; j++) {
      if (i - j >= 0 && i - j < input_size) {
        output[i] += input[i - j] * filter[j];
      }
    }
  }
}

// Define the main function
int main() {
  // Generate the input signal
  for (int i = 0; i < INPUT_SIZE; i++) {
    input_signal[i] = sin(2 * M_PI * i / 100);
  }

  // Generate the filter coefficients
  for (int i = 0; i < FILTER_SIZE; i++) {
    filter_coefficients[i] = 1.0 / FILTER_SIZE;
  }

  // Perform the convolution
  convolve(input_signal, INPUT_SIZE, filter_coefficients, FILTER_SIZE, output_signal);

  // Print the output signal
  for (int i = 0; i < OUTPUT_SIZE; i++) {
    printf("%f\n", output_signal[i]);
  }

  return 0;
}