//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: Alan Turing
#include <stdio.h>
#include <math.h>

// Calculate the factorial of a number
int factorial(int n) {
  if (n == 0) {
    return 1;
  } else {
    return n * factorial(n - 1);
  }
}

// Calculate the sum of the first n natural numbers
int sum_of_naturals(int n) {
  if (n == 0) {
    return 0;
  } else {
    return n + sum_of_naturals(n - 1);
  }
}

// Calculate the product of the first n natural numbers
int product_of_naturals(int n) {
  if (n == 0) {
    return 1;
  } else {
    return n * product_of_naturals(n - 1);
  }
}

// Calculate the average of the first n natural numbers
double average_of_naturals(int n) {
  return (double)sum_of_naturals(n) / n;
}

// Calculate the standard deviation of the first n natural numbers
double standard_deviation_of_naturals(int n) {
  double mean = average_of_naturals(n);
  double sum_of_squared_differences = 0;
  for (int i = 1; i <= n; i++) {
    sum_of_squared_differences += pow(i - mean, 2);
  }
  return sqrt(sum_of_squared_differences / n);
}

// Calculate the median of the first n natural numbers
double median_of_naturals(int n) {
  if (n % 2 == 0) {
    return (double)(sum_of_naturals(n / 2) + sum_of_naturals(n / 2 + 1)) / 2;
  } else {
    return (double)sum_of_naturals(n / 2 + 1);
  }
}

// Calculate the mode of the first n natural numbers
int mode_of_naturals(int n) {
  int max_count = 0;
  int mode = 0;
  for (int i = 1; i <= n; i++) {
    int count = 0;
    for (int j = 1; j <= n; j++) {
      if (i == j) {
        count++;
      }
    }
    if (count > max_count) {
      max_count = count;
      mode = i;
    }
  }
  return mode;
}

// Calculate the range of the first n natural numbers
int range_of_naturals(int n) {
  return sum_of_naturals(n) - 1;
}

// Calculate the interquartile range of the first n natural numbers
double interquartile_range_of_naturals(int n) {
  double q1 = median_of_naturals(n / 4);
  double q3 = median_of_naturals(3 * n / 4);
  return q3 - q1;
}

int main() {
  printf("Factorial of 5: %d\n", factorial(5));
  printf("Sum of the first 10 natural numbers: %d\n", sum_of_naturals(10));
  printf("Product of the first 5 natural numbers: %d\n", product_of_naturals(5));
  printf("Average of the first 10 natural numbers: %f\n", average_of_naturals(10));
  printf("Standard deviation of the first 10 natural numbers: %f\n", standard_deviation_of_naturals(10));
  printf("Median of the first 10 natural numbers: %f\n", median_of_naturals(10));
  printf("Mode of the first 10 natural numbers: %d\n", mode_of_naturals(10));
  printf("Range of the first 10 natural numbers: %d\n", range_of_naturals(10));
  printf("Interquartile range of the first 10 natural numbers: %f\n", interquartile_range_of_naturals(10));
  return 0;
}