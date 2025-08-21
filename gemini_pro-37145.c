//GEMINI-pro DATASET v1.0 Category: Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_SAMPLES 100000
#define NUM_BINS 10

double rand_double() {
  return (double)rand() / (double)RAND_MAX;
}

int main() {
  // Generate a distribution of random numbers
  double samples[NUM_SAMPLES];
  for (int i = 0; i < NUM_SAMPLES; i++) {
    samples[i] = rand_double();
  }

  // Calculate the mean and standard deviation of the distribution
  double mean = 0.0;
  double stddev = 0.0;
  for (int i = 0; i < NUM_SAMPLES; i++) {
    mean += samples[i];
  }
  mean /= NUM_SAMPLES;
  for (int i = 0; i < NUM_SAMPLES; i++) {
    stddev += pow(samples[i] - mean, 2);
  }
  stddev = sqrt(stddev / (NUM_SAMPLES - 1));

  // Create a histogram of the distribution
  int bins[NUM_BINS];
  for (int i = 0; i < NUM_BINS; i++) {
    bins[i] = 0;
  }
  for (int i = 0; i < NUM_SAMPLES; i++) {
    int bin = (int)(NUM_BINS * samples[i]);
    bins[bin]++;
  }

  // Print the histogram
  printf("Histogram:\n");
  for (int i = 0; i < NUM_BINS; i++) {
    double bin_min = i * (1.0 / NUM_BINS);
    double bin_max = (i + 1) * (1.0 / NUM_BINS);
    printf("[%f, %f): %d\n", bin_min, bin_max, bins[i]);
  }

  // Print the mean and standard deviation
  printf("Mean: %f\n", mean);
  printf("Standard deviation: %f\n", stddev);

  return 0;
}