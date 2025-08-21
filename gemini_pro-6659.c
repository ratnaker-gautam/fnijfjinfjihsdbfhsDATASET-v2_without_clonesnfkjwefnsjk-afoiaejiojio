//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <math.h>

// Define the number of elements in the array
#define ARRAY_SIZE 1000000

// Define the number of iterations for the benchmark
#define ITERATIONS 1000

// Declare the array
int32_t array[ARRAY_SIZE];

// Function to generate random numbers
void generate_random_numbers() {
  srand(time(NULL));
  for (int32_t i = 0; i < ARRAY_SIZE; i++) {
    array[i] = rand() % 1000000;
  }
}

// Function to calculate the sum of the array
int32_t calculate_sum() {
  int32_t sum = 0;
  for (int32_t i = 0; i < ARRAY_SIZE; i++) {
    sum += array[i];
  }
  return sum;
}

// Function to benchmark the sum calculation
void benchmark_sum() {
  int32_t sum;
  clock_t start, end;
  double time_taken;

  // Start the clock
  start = clock();

  // Calculate the sum of the array ITERATIONS times
  for (int32_t i = 0; i < ITERATIONS; i++) {
    sum = calculate_sum();
  }

  // Stop the clock
  end = clock();

  // Calculate the time taken
  time_taken = (double)(end - start) / CLOCKS_PER_SEC;

  // Print the sum and the time taken
  printf("Sum: %d\n", sum);
  printf("Time taken: %.6f seconds\n", time_taken);
}

int main() {
  // Generate random numbers
  generate_random_numbers();

  // Benchmark the sum calculation
  benchmark_sum();

  return 0;
}