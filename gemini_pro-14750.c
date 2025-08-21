//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 1000000

int main() {
  // Initialize variables
  int i, j, k;
  double a[MAX_SIZE], b[MAX_SIZE], c[MAX_SIZE];

  // Generate random data
  srand(time(NULL));
  for (i = 0; i < MAX_SIZE; i++) {
    a[i] = rand() / (double)RAND_MAX;
    b[i] = rand() / (double)RAND_MAX;
  }

  // Compute the dot product of vectors a and b
  double dot_product = 0.0;
  for (i = 0; i < MAX_SIZE; i++) {
    dot_product += a[i] * b[i];
  }

  // Compute the sum of squares of vector c
  double sum_of_squares = 0.0;
  for (i = 0; i < MAX_SIZE; i++) {
    c[i] = a[i] + b[i];
    sum_of_squares += c[i] * c[i];
  }

  // Compute the mean and standard deviation of vector c
  double mean = 0.0;
  double stddev = 0.0;
  for (i = 0; i < MAX_SIZE; i++) {
    mean += c[i];
  }
  mean /= MAX_SIZE;
  for (i = 0; i < MAX_SIZE; i++) {
    stddev += (c[i] - mean) * (c[i] - mean);
  }
  stddev /= MAX_SIZE;

  // Print the results
  printf("Dot product: %f\n", dot_product);
  printf("Sum of squares: %f\n", sum_of_squares);
  printf("Mean: %f\n", mean);
  printf("Standard deviation: %f\n", stddev);

  return 0;
}