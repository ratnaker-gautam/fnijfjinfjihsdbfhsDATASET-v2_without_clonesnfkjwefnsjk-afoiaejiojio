//GEMINI-pro DATASET v1.0 Category: Educational ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Calculate the mean of an array of doubles
double mean(double *data, int n) {
  double sum = 0;
  for (int i = 0; i < n; i++) {
    sum += data[i];
  }
  return sum / n;
}

// Calculate the standard deviation of an array of doubles
double stddev(double *data, int n) {
  double mean_value = mean(data, n);
  double sum_squared_diff = 0;
  for (int i = 0; i < n; i++) {
    sum_squared_diff += pow(data[i] - mean_value, 2);
  }
  return sqrt(sum_squared_diff / n);
}

// Calculate the correlation coefficient between two arrays of doubles
double corr(double *data1, double *data2, int n) {
  double mean1 = mean(data1, n);
  double mean2 = mean(data2, n);
  double sum_diff_products = 0;
  for (int i = 0; i < n; i++) {
    sum_diff_products += (data1[i] - mean1) * (data2[i] - mean2);
  }
  return sum_diff_products / (n * stddev(data1, n) * stddev(data2, n));
}

// Generate a random sample from a normal distribution
double randn(double mean, double stddev) {
  double u1 = (double) rand() / RAND_MAX;
  double u2 = (double) rand() / RAND_MAX;
  return mean + stddev * sqrt(-2.0 * log(u1)) * cos(2.0 * M_PI * u2);
}

int main() {
  // Generate a random sample of 1000 data points from a normal distribution
  double data[1000];
  for (int i = 0; i < 1000; i++) {
    data[i] = randn(0, 1);
  }

  // Calculate the mean and standard deviation of the data
  double mean_value = mean(data, 1000);
  double stddev_value = stddev(data, 1000);

  // Calculate the correlation coefficient between the data and a random sample from another normal distribution
  double data2[1000];
  for (int i = 0; i < 1000; i++) {
    data2[i] = randn(1, 2);
  }
  double corr_value = corr(data, data2, 1000);

  // Print the results
  printf("Mean: %f\n", mean_value);
  printf("Standard deviation: %f\n", stddev_value);
  printf("Correlation coefficient: %f\n", corr_value);

  return 0;
}