//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the sample rate and the number of samples
#define SAMPLE_RATE 44100
#define NUM_SAMPLES 1024

// Define the input signal
float input_signal[NUM_SAMPLES];

// Define the output signal
float output_signal[NUM_SAMPLES];

// Define the filter coefficients
float filter_coefficients[5] = {0.1, 0.2, 0.3, 0.4, 0.5};

// Define the filter order
#define FILTER_ORDER 4

// Filter the input signal
void filter_signal() {
  for (int i = 0; i < NUM_SAMPLES; i++) {
    // Calculate the output sample
    output_signal[i] = 0;
    for (int j = 0; j <= FILTER_ORDER; j++) {
      if (i - j >= 0) {
        output_signal[i] += filter_coefficients[j] * input_signal[i - j];
      }
    }
  }
}

// Generate a sine wave
void generate_sine_wave() {
  for (int i = 0; i < NUM_SAMPLES; i++) {
    input_signal[i] = sin(2 * M_PI * 440 * i / SAMPLE_RATE);
  }
}

// Print the output signal
void print_output_signal() {
  for (int i = 0; i < NUM_SAMPLES; i++) {
    printf("%f\n", output_signal[i]);
  }
}

int main() {
  // Generate a sine wave
  generate_sine_wave();

  // Filter the input signal
  filter_signal();

  // Print the output signal
  print_output_signal();

  return 0;
}