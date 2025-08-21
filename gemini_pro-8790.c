//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Custom comparison function for quicksort
int compare(const void *a, const void *b) {
  return *(int *)a - *(int *)b;
}

// Custom function to generate random numbers
int generateRandomNumber(int max) {
  return rand() % max;
}

// Custom function to populate an array with random numbers
void populateArray(int *array, int size, int max) {
  for (int i = 0; i < size; i++) {
    array[i] = generateRandomNumber(max);
  }
}

// Custom function to print an array
void printArray(int *array, int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", array[i]);
  }
  printf("\n");
}

// Custom function to run quicksort on an array
void quicksort(int *array, int size) {
  qsort(array, size, sizeof(int), compare);
}

// Custom function to benchmark the quicksort function
void benchmarkQuicksort(int size) {
  // Allocate memory for the array
  int *array = (int *)malloc(sizeof(int) * size);
  if (array == NULL) {
    printf("Error allocating memory for the array.\n");
    return;
  }

  // Populate the array with random numbers
  populateArray(array, size, 100000);

  // Start the clock
  clock_t start = clock();

  // Run quicksort on the array
  quicksort(array, size);

  // Stop the clock
  clock_t end = clock();

  // Calculate the time taken to sort the array
  double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

  // Print the results
  printf("Time taken to sort an array of size %d: %f seconds\n", size, time_taken);

  // Free the memory allocated for the array
  free(array);
}

int main() {
  // Benchmark quicksort for different array sizes
  for (int i = 1000; i <= 100000; i *= 10) {
    benchmarkQuicksort(i);
  }

  return 0;
}