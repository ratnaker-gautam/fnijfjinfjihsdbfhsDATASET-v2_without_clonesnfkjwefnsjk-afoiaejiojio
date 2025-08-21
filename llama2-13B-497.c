//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define ARRAY_SIZE 10

// Custom sorting function that combines bubble sort and insertion sort
void sortArray(int arr[ARRAY_SIZE]) {
  int i, j, temp;

  // Bubble sort phase
  for (i = 0; i < ARRAY_SIZE - 1; i++) {
    for (j = 0; j < ARRAY_SIZE - i - 1; j++) {
      if (arr[j] > arr[j + 1]) {
        temp = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = temp;
      }
    }
  }

  // Insertion sort phase
  for (i = 0; i < ARRAY_SIZE - 1; i++) {
    for (j = i + 1; j < ARRAY_SIZE; j++) {
      if (arr[i] > arr[j]) {
        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
      }
    }
  }
}

int main() {
  int arr[ARRAY_SIZE] = {5, 2, 8, 3, 1, 4, 6, 7, 0};
  int i;

  printf("Original array: ");
  for (i = 0; i < ARRAY_SIZE; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  sortArray(arr);

  printf("Sorted array: ");
  for (i = 0; i < ARRAY_SIZE; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}