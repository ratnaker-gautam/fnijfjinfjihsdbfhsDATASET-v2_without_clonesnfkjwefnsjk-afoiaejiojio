//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the array size
#define ARRAY_SIZE 1000000

// Define the number of iterations
#define ITERATIONS 1000

// Create the array of integers
int array[ARRAY_SIZE];

// Function to initialize the array with random numbers
void initialize_array() {
  for (int i = 0; i < ARRAY_SIZE; i++) {
    array[i] = rand() % 1000;
  }
}

// Function to calculate the average of the array
double calculate_average() {
  double sum = 0;
  for (int i = 0; i < ARRAY_SIZE; i++) {
    sum += array[i];
  }
  return sum / ARRAY_SIZE;
}

// Function to benchmark the calculation of the average
void benchmark_average() {
  clock_t start, end;
  double average;

  // Start the clock
  start = clock();

  // Calculate the average of the array
  for (int i = 0; i < ITERATIONS; i++) {
    average = calculate_average();
  }

  // Stop the clock
  end = clock();

  // Calculate the elapsed time
  double elapsed_time = ((double)(end - start)) / CLOCKS_PER_SEC;

  // Print the results
  printf("Average of the array: %.2f\n", average);
  printf("Elapsed time: %.6f seconds\n", elapsed_time);
}

// Main function
int main() {
  // Initialize the array with random numbers
  initialize_array();

  // Benchmark the calculation of the average
  benchmark_average();

  return 0;
}