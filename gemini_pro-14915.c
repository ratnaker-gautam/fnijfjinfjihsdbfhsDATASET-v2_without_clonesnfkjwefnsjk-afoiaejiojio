//GEMINI-pro DATASET v1.0 Category: File handling ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Function to calculate mean
double mean(int *data, int n) {
  double sum = 0;
  for (int i = 0; i < n; i++) {
    sum += data[i];
  }
  return sum / n;
}

// Function to calculate standard deviation
double stddev(int *data, int n) {
  double mean_val = mean(data, n);
  double sum_of_squared_diff = 0;
  for (int i = 0; i < n; i++) {
    sum_of_squared_diff += pow(data[i] - mean_val, 2);
  }
  return sqrt(sum_of_squared_diff / n);
}

// Function to calculate covariance
double covariance(int *x, int *y, int n) {
  double mean_x = mean(x, n);
  double mean_y = mean(y, n);
  double sum_of_products = 0;
  for (int i = 0; i < n; i++) {
    sum_of_products += (x[i] - mean_x) * (y[i] - mean_y);
  }
  return sum_of_products / n;
}

// Function to calculate correlation coefficient
double correlation(int *x, int *y, int n) {
  double cov = covariance(x, y, n);
  double stddev_x = stddev(x, n);
  double stddev_y = stddev(y, n);
  return cov / (stddev_x * stddev_y);
}

// Function to perform linear regression
void linear_regression(int *x, int *y, int n, double *slope, double *intercept) {
  double mean_x = mean(x, n);
  double mean_y = mean(y, n);
  double sum_of_squared_diff_x = 0;
  double sum_of_products = 0;
  for (int i = 0; i < n; i++) {
    sum_of_squared_diff_x += pow(x[i] - mean_x, 2);
    sum_of_products += (x[i] - mean_x) * (y[i] - mean_y);
  }
  *slope = sum_of_products / sum_of_squared_diff_x;
  *intercept = mean_y - (*slope) * mean_x;
}

int main() {
  // Open the data file
  FILE *fp = fopen("data.txt", "r");
  if (fp == NULL) {
    perror("Error opening file");
    return EXIT_FAILURE;
  }

  // Read the data from the file
  int n;
  fscanf(fp, "%d", &n);
  int x[n], y[n];
  for (int i = 0; i < n; i++) {
    fscanf(fp, "%d %d", &x[i], &y[i]);
  }

  // Close the file
  fclose(fp);

  // Calculate the mean, standard deviation, covariance, and correlation coefficient
  double mean_x = mean(x, n);
  double mean_y = mean(y, n);
  double stddev_x = stddev(x, n);
  double stddev_y = stddev(y, n);
  double cov = covariance(x, y, n);
  double corr = correlation(x, y, n);

  // Print the results
  printf("Mean of x: %.2f\n", mean_x);
  printf("Mean of y: %.2f\n", mean_y);
  printf("Standard deviation of x: %.2f\n", stddev_x);
  printf("Standard deviation of y: %.2f\n", stddev_y);
  printf("Covariance: %.2f\n", cov);
  printf("Correlation coefficient: %.2f\n", corr);

  // Perform linear regression
  double slope, intercept;
  linear_regression(x, y, n, &slope, &intercept);

  // Print the regression line equation
  printf("Regression line equation: y = %.2f + %.2fx\n", intercept, slope);

  return EXIT_SUCCESS;
}