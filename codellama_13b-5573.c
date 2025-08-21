//Code Llama-13B DATASET v1.0 Category: Performance-Critical Component ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 10000000

int main() {
  int *array = (int *)malloc(NUM_ELEMENTS * sizeof(int));
  srand(time(NULL));

  for (int i = 0; i < NUM_ELEMENTS; i++) {
    array[i] = rand() % 100;
  }

  // Sort the array using the merge sort algorithm
  mergeSort(array, 0, NUM_ELEMENTS - 1);

  // Print the sorted array
  for (int i = 0; i < NUM_ELEMENTS; i++) {
    printf("%d ", array[i]);
  }
  printf("\n");

  return 0;
}

void mergeSort(int *array, int start, int end) {
  if (start >= end) {
    return;
  }

  int mid = (start + end) / 2;
  mergeSort(array, start, mid);
  mergeSort(array, mid + 1, end);

  merge(array, start, mid, end);
}

void merge(int *array, int start, int mid, int end) {
  int *temp = (int *)malloc((end - start + 1) * sizeof(int));

  int i = start;
  int j = mid + 1;
  int k = 0;

  while (i <= mid && j <= end) {
    if (array[i] <= array[j]) {
      temp[k++] = array[i++];
    } else {
      temp[k++] = array[j++];
    }
  }

  while (i <= mid) {
    temp[k++] = array[i++];
  }

  while (j <= end) {
    temp[k++] = array[j++];
  }

  for (int i = start; i <= end; i++) {
    array[i] = temp[i - start];
  }

  free(temp);
}