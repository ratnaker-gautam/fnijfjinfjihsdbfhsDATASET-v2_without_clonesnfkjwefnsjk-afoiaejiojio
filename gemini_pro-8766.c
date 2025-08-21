//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the sample rate and the number of samples
#define SAMPLE_RATE 44100
#define NUM_SAMPLES 1024

// Define the input signal
double input_signal[NUM_SAMPLES];

// Define the output signal
double output_signal[NUM_SAMPLES];

// Define the filter coefficients
double filter_coefficients[5] = {0.25, 0.5, 0.25, 0, 0};

// Define the filter order
int filter_order = 4;

// Function to generate the input signal
void generate_input_signal() {
  for (int i = 0; i < NUM_SAMPLES; i++) {
    input_signal[i] = sin(2 * M_PI * 1000 * i / SAMPLE_RATE);
  }
}

// Function to apply the filter to the input signal
void apply_filter() {
  for (int i = 0; i < NUM_SAMPLES; i++) {
    double sum = 0;
    for (int j = 0; j <= filter_order; j++) {
      sum += filter_coefficients[j] * input_signal[i - j];
    }
    output_signal[i] = sum;
  }
}

// Function to write the output signal to a file
void write_output_signal() {
  FILE *fp = fopen("output.txt", "w");
  for (int i = 0; i < NUM_SAMPLES; i++) {
    fprintf(fp, "%f\n", output_signal[i]);
  }
  fclose(fp);
}

int main() {
  // Generate the input signal
  generate_input_signal();

  // Apply the filter to the input signal
  apply_filter();

  // Write the output signal to a file
  write_output_signal();

  return 0;
}