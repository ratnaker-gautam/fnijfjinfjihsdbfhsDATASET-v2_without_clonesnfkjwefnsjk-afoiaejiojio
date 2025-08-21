//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the mean of an array of doubles
double mean(double *data, int n) {
  if (n == 0) {
    return 0;
  } else {
    return (data[n - 1] + (n - 1) * mean(data, n - 1)) / n;
  }
}

// Function to calculate the standard deviation of an array of doubles
double stdev(double *data, int n) {
  if (n == 0) {
    return 0;
  } else {
    double m = mean(data, n);
    double sum_of_squares = 0;
    for (int i = 0; i < n; i++) {
      sum_of_squares += pow(data[i] - m, 2);
    }
    return sqrt(sum_of_squares / (n - 1));
  }
}

// Function to calculate the correlation coefficient between two arrays of doubles
double corr(double *data1, double *data2, int n) {
  if (n == 0) {
    return 0;
  } else {
    double m1 = mean(data1, n);
    double m2 = mean(data2, n);
    double sum_of_products = 0;
    for (int i = 0; i < n; i++) {
      sum_of_products += (data1[i] - m1) * (data2[i] - m2);
    }
    return sum_of_products / ((n - 1) * stdev(data1, n) * stdev(data2, n));
  }
}

// Function to calculate the linear regression line for two arrays of doubles
double *linear_regression(double *data1, double *data2, int n) {
  if (n == 0) {
    return NULL;
  } else {
    double m1 = mean(data1, n);
    double m2 = mean(data2, n);
    double sum_of_products = 0;
    for (int i = 0; i < n; i++) {
      sum_of_products += (data1[i] - m1) * (data2[i] - m2);
    }
    double slope = sum_of_products / ((n - 1) * stdev(data1, n) * stdev(data2, n));
    double intercept = m2 - slope * m1;
    double *line = malloc(2 * sizeof(double));
    line[0] = slope;
    line[1] = intercept;
    return line;
  }
}

int main() {
  // Example data
  double data1[] = {1, 2, 3, 4, 5};
  double data2[] = {2, 4, 6, 8, 10};
  int n = sizeof(data1) / sizeof(data1[0]);

  // Calculate the mean, standard deviation, and correlation coefficient
  printf("Mean of data1: %f\n", mean(data1, n));
  printf("Standard deviation of data1: %f\n", stdev(data1, n));
  printf("Mean of data2: %f\n", mean(data2, n));
  printf("Standard deviation of data2: %f\n", stdev(data2, n));
  printf("Correlation coefficient between data1 and data2: %f\n", corr(data1, data2, n));

  // Calculate the linear regression line
  double *line = linear_regression(data1, data2, n);
  printf("Linear regression line: y = %fx + %f\n", line[0], line[1]);

  return 0;
}