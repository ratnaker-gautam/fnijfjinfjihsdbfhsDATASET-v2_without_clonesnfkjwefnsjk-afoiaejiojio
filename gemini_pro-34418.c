//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of samples
#define NUM_SAMPLES 1024

// Define the sampling frequency
#define Fs 1000

// Define the cutoff frequency
#define Fc 100

// Create a function to generate a sine wave
double generate_sine_wave(double t) {
  return sin(2 * M_PI * t * Fc);
}

// Create a function to apply a moving average filter to a signal
double moving_average_filter(double *signal, int n) {
  double sum = 0;
  for (int i = 0; i < n; i++) {
    sum += signal[i];
  }
  return sum / n;
}

// Create a function to plot a signal
void plot_signal(double *signal, int n) {
  for (int i = 0; i < n; i++) {
    printf("%f\n", signal[i]);
  }
}

int main() {
  // Create a signal
  double signal[NUM_SAMPLES];
  for (int i = 0; i < NUM_SAMPLES; i++) {
    signal[i] = generate_sine_wave(i / Fs);
  }

  // Apply a moving average filter to the signal
  double filtered_signal[NUM_SAMPLES];
  for (int i = 0; i < NUM_SAMPLES; i++) {
    filtered_signal[i] = moving_average_filter(signal, i + 1);
  }

  // Plot the original and filtered signals
  plot_signal(signal, NUM_SAMPLES);
  plot_signal(filtered_signal, NUM_SAMPLES);

  return 0;
}