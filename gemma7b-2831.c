//Gemma-7B DATASET v1.0 Category: System boot optimizer ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main() {
  // Seed the random number generator
  srand(time(NULL));

  // Allocate memory for a big array
  int *arr = (int *)malloc(100000 * sizeof(int));

  // Fill the array with random numbers
  for (int i = 0; i < 100000; i++) {
    arr[i] = rand() % 1000;
  }

  // Sort the array in descending order using quicksort
  quickSort(arr, 0, 99999);

  // Print the sorted array
  for (int i = 0; i < 100000; i++) {
    printf("%d ", arr[i]);
  }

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
  int pivot = arr[high];
  int i = (low - 1);

  for (int j = low; j < high; j++) {
    if (arr[j] <= pivot) {
      i++;

      int temp = arr[i];
      arr[i] = arr[j];
      arr[j] = temp;
    }
  }

  int temp = arr[i + 1];
  arr[i + 1] = arr[high];
  arr[high] = temp;

  return (i + 1);
}