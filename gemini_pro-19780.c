//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the size of the array
#define ARRAY_SIZE 1000000

// Define the number of iterations
#define ITERATIONS 10000

// Create an array of integers
int array[ARRAY_SIZE];

// Initialize the array with random values
void initialize_array() {
  for (int i = 0; i < ARRAY_SIZE; i++) {
    array[i] = rand() % 1000;
  }
}

// Find the minimum value in the array
int find_minimum() {
  int min = array[0];
  for (int i = 1; i < ARRAY_SIZE; i++) {
    if (array[i] < min) {
      min = array[i];
    }
  }
  return min;
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the array
  initialize_array();

  // Start the timer
  clock_t start = clock();

  // Find the minimum value in the array ITERATIONS times
  for (int i = 0; i < ITERATIONS; i++) {
    find_minimum();
  }

  // Stop the timer
  clock_t end = clock();

  // Calculate the time taken to find the minimum value
  double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

  // Print the time taken to find the minimum value
  printf("Time taken to find the minimum value: %f seconds\n", time_taken);

  return 0;
}