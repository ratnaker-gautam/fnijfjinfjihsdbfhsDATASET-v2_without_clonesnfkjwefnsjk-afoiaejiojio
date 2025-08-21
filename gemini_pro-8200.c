//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the input signal
#define INPUT_SIZE 1024
double input_signal[INPUT_SIZE];

// Define the filter coefficients
#define FILTER_SIZE 64
double filter_coefficients[FILTER_SIZE];

// Define the output signal
#define OUTPUT_SIZE (INPUT_SIZE + FILTER_SIZE - 1)
double output_signal[OUTPUT_SIZE];

// Function to generate the input signal
void generate_input_signal()
{
  for (int i = 0; i < INPUT_SIZE; i++) {
    input_signal[i] = sin(2 * M_PI * 100 * i / INPUT_SIZE);
  }
}

// Function to generate the filter coefficients
void generate_filter_coefficients()
{
  for (int i = 0; i < FILTER_SIZE; i++) {
    filter_coefficients[i] = 0.5 * (1 + cos(2 * M_PI * i / FILTER_SIZE));
  }
}

// Function to perform the convolution
void convolve()
{
  for (int i = 0; i < OUTPUT_SIZE; i++) {
    output_signal[i] = 0;
    for (int j = 0; j < FILTER_SIZE; j++) {
      if (i - j >= 0 && i - j < INPUT_SIZE) {
        output_signal[i] += input_signal[i - j] * filter_coefficients[j];
      }
    }
  }
}

// Function to print the output signal
void print_output_signal()
{
  for (int i = 0; i < OUTPUT_SIZE; i++) {
    printf("%f ", output_signal[i]);
  }
  printf("\n");
}

int main()
{
  // Generate the input signal
  generate_input_signal();

  // Generate the filter coefficients
  generate_filter_coefficients();

  // Perform the convolution
  convolve();

  // Print the output signal
  print_output_signal();

  return 0;
}