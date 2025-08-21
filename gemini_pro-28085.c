//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Allocate an array of size 'n'
int *alloc_array(int n) {
  int *arr = malloc(n * sizeof(int));
  if (arr == NULL) {
    perror("malloc");
    exit(1);
  }
  return arr;
}

// Fill the array with random numbers
void fill_array(int *arr, int n) {
  for (int i = 0; i < n; i++) {
    arr[i] = rand();
  }
}

// Sort the array using a simple sorting algorithm
void sort_array(int *arr, int n) {
  for (int i = 0; i < n - 1; i++) {
    for (int j = i + 1; j < n; j++) {
      if (arr[i] > arr[j]) {
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
      }
    }
  }
}

// Measure the time taken to sort the array
double measure_time(int *arr, int n) {
  clock_t start = clock();
  sort_array(arr, n);
  clock_t end = clock();
  double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
  return time_taken;
}

// Print the results
void print_results(int n, double time_taken) {
  printf("Sorted %d elements in %.6f seconds\n", n, time_taken);
}

int main() {
  // Set the size of the array
  int n = 1000000;

  // Allocate the array
  int *arr = alloc_array(n);

  // Fill the array with random numbers
  fill_array(arr, n);

  // Measure the time taken to sort the array
  double time_taken = measure_time(arr, n);

  // Print the results
  print_results(n, time_taken);

  // Free the memory allocated for the array
  free(arr);

  return 0;
}