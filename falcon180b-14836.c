//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 1000000

// Function to calculate the mean of an array of doubles
double calculate_mean(double *array, int size) {
  double sum = 0;
  for (int i = 0; i < size; i++) {
    sum += array[i];
  }
  return sum / size;
}

// Function to calculate the standard deviation of an array of doubles
double calculate_std_dev(double *array, int size) {
  double mean = calculate_mean(array, size);
  double sum = 0;
  for (int i = 0; i < size; i++) {
    sum += pow(array[i] - mean, 2);
  }
  return sqrt(sum / size);
}

int main() {
  double *array;
  int size = N;

  // Allocate memory for the array
  array = (double *) malloc(size * sizeof(double));
  if (array == NULL) {
    printf("Error: Memory allocation failed.\n");
    exit(1);
  }

  // Fill the array with random numbers between 0 and 1
  srand(time(NULL));
  for (int i = 0; i < size; i++) {
    array[i] = rand() / (double) RAND_MAX;
  }

  // Calculate the mean and standard deviation of the array
  double mean = calculate_mean(array, size);
  double std_dev = calculate_std_dev(array, size);

  // Print the results
  printf("Mean: %.6f\n", mean);
  printf("Standard deviation: %.6f\n", std_dev);

  // Free the memory allocated for the array
  free(array);

  return 0;
}