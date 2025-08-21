//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <float.h>

// Define the minimum and maximum signal strengths.
#define MIN_SIGNAL -100
#define MAX_SIGNAL 0

// Define the number of samples to take.
#define NUM_SAMPLES 1000

// Generate a random signal strength.
double generate_signal_strength() {
  return MIN_SIGNAL + (double)rand() / (double)RAND_MAX * (MAX_SIGNAL - MIN_SIGNAL);
}

// Calculate the mean of an array of signal strengths.
double calculate_mean(double *signal_strengths, int num_samples) {
  double sum = 0;
  for (int i = 0; i < num_samples; i++) {
    sum += signal_strengths[i];
  }
  return sum / num_samples;
}

// Calculate the standard deviation of an array of signal strengths.
double calculate_standard_deviation(double *signal_strengths, int num_samples) {
  double mean = calculate_mean(signal_strengths, num_samples);
  double sum_of_squared_differences = 0;
  for (int i = 0; i < num_samples; i++) {
    sum_of_squared_differences += pow(signal_strengths[i] - mean, 2);
  }
  return sqrt(sum_of_squared_differences / num_samples);
}

// Print the results of the signal strength analysis.
void print_results(double mean, double standard_deviation) {
  printf("Mean signal strength: %.2f dBm\n", mean);
  printf("Standard deviation of signal strength: %.2f dBm\n", standard_deviation);
}

// Main function.
int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Generate an array of random signal strengths.
  double signal_strengths[NUM_SAMPLES];
  for (int i = 0; i < NUM_SAMPLES; i++) {
    signal_strengths[i] = generate_signal_strength();
  }

  // Calculate the mean and standard deviation of the signal strengths.
  double mean = calculate_mean(signal_strengths, NUM_SAMPLES);
  double standard_deviation = calculate_standard_deviation(signal_strengths, NUM_SAMPLES);

  // Print the results of the signal strength analysis.
  print_results(mean, standard_deviation);

  return 0;
}