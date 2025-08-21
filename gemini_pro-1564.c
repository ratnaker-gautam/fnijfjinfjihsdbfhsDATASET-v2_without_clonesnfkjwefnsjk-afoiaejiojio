//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the mean of an array
double mean(double *data, int n) {
  double sum = 0;
  for (int i = 0; i < n; i++) {
    sum += data[i];
  }
  return sum / n;
}

// Function to calculate the variance of an array
double variance(double *data, int n) {
  double meanValue = mean(data, n);
  double sum = 0;
  for (int i = 0; i < n; i++) {
    sum += pow(data[i] - meanValue, 2);
  }
  return sum / (n - 1);
}

// Function to calculate the standard deviation of an array
double standardDeviation(double *data, int n) {
  return sqrt(variance(data, n));
}

// Function to calculate the covariance of two arrays
double covariance(double *data1, double *data2, int n) {
  double mean1 = mean(data1, n);
  double mean2 = mean(data2, n);
  double sum = 0;
  for (int i = 0; i < n; i++) {
    sum += (data1[i] - mean1) * (data2[i] - mean2);
  }
  return sum / (n - 1);
}

// Function to calculate the correlation coefficient of two arrays
double correlationCoefficient(double *data1, double *data2, int n) {
  double cov = covariance(data1, data2, n);
  double std1 = standardDeviation(data1, n);
  double std2 = standardDeviation(data2, n);
  return cov / (std1 * std2);
}

int main() {
  // Define the data arrays
  double data1[] = {1, 2, 3, 4, 5};
  double data2[] = {2, 4, 6, 8, 10};
  int n = sizeof(data1) / sizeof(data1[0]);

  // Calculate the mean, variance, and standard deviation of data1
  double mean1 = mean(data1, n);
  double variance1 = variance(data1, n);
  double std1 = standardDeviation(data1, n);

  // Calculate the mean, variance, and standard deviation of data2
  double mean2 = mean(data2, n);
  double variance2 = variance(data2, n);
  double std2 = standardDeviation(data2, n);

  // Calculate the covariance and correlation coefficient of data1 and data2
  double cov = covariance(data1, data2, n);
  double corr = correlationCoefficient(data1, data2, n);

  // Print the results
  printf("Mean of data1: %lf\n", mean1);
  printf("Variance of data1: %lf\n", variance1);
  printf("Standard deviation of data1: %lf\n", std1);
  printf("Mean of data2: %lf\n", mean2);
  printf("Variance of data2: %lf\n", variance2);
  printf("Standard deviation of data2: %lf\n", std2);
  printf("Covariance of data1 and data2: %lf\n", cov);
  printf("Correlation coefficient of data1 and data2: %lf\n", corr);

  return 0;
}