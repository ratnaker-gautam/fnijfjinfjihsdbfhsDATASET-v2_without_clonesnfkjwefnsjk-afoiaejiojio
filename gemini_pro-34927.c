//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the arrays
#define SIZE 1000000

// Declare the arrays
int arr1[SIZE];
int arr2[SIZE];

// Function to initialize the arrays
void initialize_arrays() {
  for (int i = 0; i < SIZE; i++) {
    arr1[i] = rand() % 100;
    arr2[i] = rand() % 100;
  }
}

// Function to add the elements of the arrays
int add_arrays() {
  int sum = 0;
  for (int i = 0; i < SIZE; i++) {
    sum += arr1[i] + arr2[i];
  }
  return sum;
}

// Function to subtract the elements of the arrays
int subtract_arrays() {
  int difference = 0;
  for (int i = 0; i < SIZE; i++) {
    difference += arr1[i] - arr2[i];
  }
  return difference;
}

// Function to multiply the elements of the arrays
int multiply_arrays() {
  int product = 1;
  for (int i = 0; i < SIZE; i++) {
    product *= arr1[i] * arr2[i];
  }
  return product;
}

// Function to divide the elements of the arrays
int divide_arrays() {
  int quotient = 0;
  for (int i = 0; i < SIZE; i++) {
    quotient += arr1[i] / arr2[i];
  }
  return quotient;
}

// Function to benchmark the array operations
void benchmark_array_operations() {
  // Initialize the arrays
  initialize_arrays();

  // Start the timer
  clock_t start = clock();

  // Perform the array operations
  int sum = add_arrays();
  int difference = subtract_arrays();
  int product = multiply_arrays();
  int quotient = divide_arrays();

  // Stop the timer
  clock_t end = clock();

  // Calculate the elapsed time
  double elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;

  // Print the results
  printf("Elapsed time: %f seconds\n", elapsed_time);
  printf("Sum: %d\n", sum);
  printf("Difference: %d\n", difference);
  printf("Product: %d\n", product);
  printf("Quotient: %d\n", quotient);
}

int main() {
  // Benchmark the array operations
  benchmark_array_operations();

  return 0;
}