//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the factorial of a number
int factorial(int n) {
  if (n == 0) {
    return 1;
  } else {
    return n * factorial(n - 1);
  }
}

// Function to calculate the binomial coefficient
int binomial_coefficient(int n, int k) {
  return factorial(n) / (factorial(k) * factorial(n - k));
}

// Function to calculate the sum of the first n terms of the geometric series
double geometric_series_sum(double a, double r, int n) {
  return a * (1 - pow(r, n)) / (1 - r);
}

// Function to calculate the sum of the first n terms of the arithmetic series
double arithmetic_series_sum(double a, double d, int n) {
  return n * (2 * a + (n - 1) * d) / 2;
}

// Function to calculate the sum of the first n terms of the harmonic series
double harmonic_series_sum(int n) {
  double sum = 0;
  for (int i = 1; i <= n; i++) {
    sum += 1.0 / i;
  }
  return sum;
}

int main() {
  // Calculate the factorial of 5
  int result = factorial(5);
  printf("The factorial of 5 is %d\n", result);

  // Calculate the binomial coefficient of n = 10, k = 4
  result = binomial_coefficient(10, 4);
  printf("The binomial coefficient of n = 10, k = 4 is %d\n", result);

  // Calculate the sum of the first 10 terms of the geometric series with a = 2, r = 0.5
  double sum = geometric_series_sum(2, 0.5, 10);
  printf("The sum of the first 10 terms of the geometric series with a = 2, r = 0.5 is %lf\n", sum);

  // Calculate the sum of the first 10 terms of the arithmetic series with a = 1, d = 2
  sum = arithmetic_series_sum(1, 2, 10);
  printf("The sum of the first 10 terms of the arithmetic series with a = 1, d = 2 is %lf\n", sum);

  // Calculate the sum of the first 10 terms of the harmonic series
  sum = harmonic_series_sum(10);
  printf("The sum of the first 10 terms of the harmonic series is %lf\n", sum);

  return 0;
}