//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

int main() {
  int *array;
  int i;
  clock_t start, end;
  double time_taken;

  // Allocate memory for the array
  array = (int *)malloc(ARRAY_SIZE * sizeof(int));
  if (array == NULL) {
    fprintf(stderr, "Error allocating memory for the array\n");
    return EXIT_FAILURE;
  }

  // Initialize the array with random numbers
  srand(time(NULL));
  for (i = 0; i < ARRAY_SIZE; i++) {
    array[i] = rand() % 1000;
  }

  // Start the clock
  start = clock();

  // Sort the array using the bubble sort algorithm
  for (i = 0; i < ARRAY_SIZE - 1; i++) {
    for (int j = 0; j < ARRAY_SIZE - i - 1; j++) {
      if (array[j] > array[j + 1]) {
        int temp = array[j];
        array[j] = array[j + 1];
        array[j + 1] = temp;
      }
    }
  }

  // Stop the clock
  end = clock();

  // Calculate the time taken to sort the array
  time_taken = (double)(end - start) / CLOCKS_PER_SEC;

  // Print the time taken to sort the array
  printf("Time taken to sort the array: %.6f seconds\n", time_taken);

  // Free the memory allocated for the array
  free(array);

  return EXIT_SUCCESS;
}