//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the input signal
#define INPUT_SIZE 100
#define INPUT_FREQ 100
#define INPUT_AMPLITUDE 1.0
float input_signal[INPUT_SIZE];

// Define the filter coefficients
#define FILTER_ORDER 5
float filter_coefficients[FILTER_ORDER] = {0.1, 0.2, 0.3, 0.4, 0.5};

// Define the output signal
#define OUTPUT_SIZE 100
float output_signal[OUTPUT_SIZE];

// Define the function to generate the input signal
void generate_input_signal() {
  for (int i = 0; i < INPUT_SIZE; i++) {
    input_signal[i] = INPUT_AMPLITUDE * sin(2 * M_PI * INPUT_FREQ * i / INPUT_SIZE);
  }
}

// Define the function to apply the filter to the input signal
void apply_filter() {
  for (int i = 0; i < OUTPUT_SIZE; i++) {
    // Calculate the output at time i
    output_signal[i] = 0;
    for (int j = 0; j < FILTER_ORDER; j++) {
      if (i - j >= 0) {
        output_signal[i] += filter_coefficients[j] * input_signal[i - j];
      }
    }
  }
}

// Define the function to print the output signal
void print_output_signal() {
  for (int i = 0; i < OUTPUT_SIZE; i++) {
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