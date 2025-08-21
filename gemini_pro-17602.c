//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: paranoid
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000000

// Paranoid random number generator
uint64_t paranoid_rand(void) {
  uint64_t r = 0;
  for (size_t i = 0; i < 64; i++) {
    r <<= 1;
    r |= !!rand();
  }
  return r;
}

// Paranoid benchmark function
int paranoid_benchmark(void) {
  // Allocate memory for the array
  uint64_t *array = malloc(N * sizeof(*array));
  if (array == NULL) {
    fprintf(stderr, "malloc failed\n");
    return EXIT_FAILURE;
  }

  // Initialize the array with paranoid random numbers
  for (size_t i = 0; i < N; i++) {
    array[i] = paranoid_rand();
  }

  // Paranoid sorting algorithm
  for (size_t i = 0; i < N; i++) {
    for (size_t j = i + 1; j < N; j++) {
      if (array[i] > array[j]) {
        // Paranoid swapping algorithm
        uint64_t temp = array[i];
        array[i] = array[j];
        array[j] = temp;
      }
    }
  }

  // Free the memory allocated for the array
  free(array);

  return EXIT_SUCCESS;
}

int main(void) {
  // Seed the paranoid random number generator
  srand(time(NULL));

  // Run the paranoid benchmark
  if (paranoid_benchmark() != EXIT_SUCCESS) {
    fprintf(stderr, "paranoid_benchmark failed\n");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}