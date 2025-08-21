//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the array
#define ARRAY_SIZE 1000000

// Define the number of times to run the benchmark
#define BENCHMARK_ITERATIONS 10

// Declare the array
int array[ARRAY_SIZE];

// Initialize the array with random values
void initialize_array() {
  for (int i = 0; i < ARRAY_SIZE; i++) {
    array[i] = rand() % 100;
  }
}

// Find the maximum value in the array
int find_max_value() {
  int max_value = array[0];
  for (int i = 1; i < ARRAY_SIZE; i++) {
    if (array[i] > max_value) {
      max_value = array[i];
    }
  }
  return max_value;
}

// Find the minimum value in the array
int find_min_value() {
  int min_value = array[0];
  for (int i = 1; i < ARRAY_SIZE; i++) {
    if (array[i] < min_value) {
      min_value = array[i];
    }
  }
  return min_value;
}

// Calculate the average value in the array
int calculate_average_value() {
  int sum = 0;
  for (int i = 0; i < ARRAY_SIZE; i++) {
    sum += array[i];
  }
  return sum / ARRAY_SIZE;
}

// Print the results of the benchmark
void print_results(int max_value, int min_value, int average_value) {
  printf("Maximum value: %d\n", max_value);
  printf("Minimum value: %d\n", min_value);
  printf("Average value: %d\n", average_value);
}

// Run the benchmark
void run_benchmark() {
  // Initialize the array
  initialize_array();

  // Start the timer
  clock_t start = clock();

  // Run the benchmark iterations
  for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
    // Find the maximum value in the array
    int max_value = find_max_value();

    // Find the minimum value in the array
    int min_value = find_min_value();

    // Calculate the average value in the array
    int average_value = calculate_average_value();

    // Print the results of the benchmark
    print_results(max_value, min_value, average_value);
  }

  // Stop the timer
  clock_t end = clock();

  // Calculate the elapsed time
  double elapsed_time = ((double)(end - start)) / CLOCKS_PER_SEC;

  // Print the elapsed time
  printf("Elapsed time: %f seconds\n", elapsed_time);
}

// Main function
int main() {
  // Run the benchmark
  run_benchmark();

  return 0;
}