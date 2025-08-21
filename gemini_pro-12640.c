//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of elements in the array
#define ARRAY_SIZE 10

// Define the maximum number of iterations
#define MAX_ITERATIONS 100

// Define the convergence threshold
#define CONVERGENCE_THRESHOLD 0.00001

// Declare the array
double array[ARRAY_SIZE];

// Declare the function that will be used to calculate the next value in the array
double next_value(double x) {
  return (x + 3) / 4;
}

// Declare the function that will be used to check if the array has converged
int has_converged() {
  // Calculate the difference between the current and previous values in the array
  for (int i = 1; i < ARRAY_SIZE; i++) {
    double difference = fabs(array[i] - array[i - 1]);
    if (difference > CONVERGENCE_THRESHOLD) {
      return 0;
    }
  }

  // If the difference between all the values in the array is less than the convergence threshold, then the array has converged
  return 1;
}

// Declare the main function
int main() {
  // Initialize the array with random values
  for (int i = 0; i < ARRAY_SIZE; i++) {
    array[i] = rand() / (double)RAND_MAX;
  }

  // Iterate until the array has converged or the maximum number of iterations has been reached
  int iteration = 0;
  while (!has_converged() && iteration < MAX_ITERATIONS) {
    // Calculate the next value for each element in the array
    for (int i = 0; i < ARRAY_SIZE; i++) {
      array[i] = next_value(array[i]);
    }

    // Increment the iteration counter
    iteration++;
  }

  // Print the final values in the array
  for (int i = 0; i < ARRAY_SIZE; i++) {
    printf("%.6f\n", array[i]);
  }

  return 0;
}