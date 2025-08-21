//Gemma-7B DATASET v1.0 Category: Benchmarking ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  // Benchmarking begins here

  // Allocate memory for an array of 10,000 integers
  int *arr = (int *)malloc(10000 * sizeof(int));

  // Initialize the array with random numbers
  for (int i = 0; i < 10000; i++) {
    arr[i] = rand() % 1000;
  }

  // Measure the time taken to sort the array in descending order
  clock_t start = clock();
  quickSort(arr, 0, 9999);
  clock_t end = clock();

  // Calculate the time taken in milliseconds
  long timeTaken = (end - start) * 1000 / CLOCKS_PER_SEC;

  // Print the time taken
  printf("Time taken to sort the array: %.2f milliseconds\n", timeTaken);

  // Free the memory allocated for the array
  free(arr);

  return 0;
}

void quickSort(int *arr, int low, int high) {
  if (low < high) {
    int partitionIndex = partition(arr, low, high);

    quickSort(arr, low, partitionIndex - 1);
    quickSort(arr, partitionIndex + 1, high);
  }
}

int partition(int *arr, int low, int high) {
  int pivotElement = arr[high];
  int i = low - 1;

  for (int j = low; j < high; j++) {
    if (arr[j] <= pivotElement) {
      i++;
    }
  }

  int partitionIndex = i + 1;
  swap(arr, high, partitionIndex);

  return partitionIndex;
}

void swap(int *a, int *b) {
  int temp = *a;
  *a = *b;
  *b = temp;
}