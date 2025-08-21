//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// A function to compute the mean of an array of numbers
double mean(double *arr, int n) {
  double sum = 0;
  for (int i = 0; i < n; i++) {
    sum += arr[i];
  }
  return sum / n;
}

// A function to compute the standard deviation of an array of numbers
double stddev(double *arr, int n) {
  double mean_val = mean(arr, n);
  double sum_of_squares = 0;
  for (int i = 0; i < n; i++) {
    sum_of_squares += pow(arr[i] - mean_val, 2);
  }
  return sqrt(sum_of_squares / (n - 1));
}

// A function to compute the covariance between two arrays of numbers
double covariance(double *arr1, double *arr2, int n) {
  double mean_arr1 = mean(arr1, n);
  double mean_arr2 = mean(arr2, n);
  double sum_of_products = 0;
  for (int i = 0; i < n; i++) {
    sum_of_products += (arr1[i] - mean_arr1) * (arr2[i] - mean_arr2);
  }
  return sum_of_products / (n - 1);
}

// A function to compute the correlation coefficient between two arrays of numbers
double correlation(double *arr1, double *arr2, int n) {
  double cov = covariance(arr1, arr2, n);
  double stddev_arr1 = stddev(arr1, n);
  double stddev_arr2 = stddev(arr2, n);
  return cov / (stddev_arr1 * stddev_arr2);
}

// A function to test the above functions
int main() {
  // An array of numbers
  double arr1[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
  int n = sizeof(arr1) / sizeof(arr1[0]);

  // Compute the mean, standard deviation, and covariance of the array
  double mean_val = mean(arr1, n);
  double stddev_val = stddev(arr1, n);

  // Print the results
  printf("Mean: %f\n", mean_val);
  printf("Standard deviation: %f\n", stddev_val);
  printf("Covariance: %f\n", covariance(arr1, arr1, n));
  printf("Correlation coefficient: %f\n", correlation(arr1, arr1, n));

  return 0;
}