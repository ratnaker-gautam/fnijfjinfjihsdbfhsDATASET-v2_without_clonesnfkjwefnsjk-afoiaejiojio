//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define SORT_MAX 10000

void sort_irregular(int arr[], int low, int high) {
  int i, j, k, t;
  char direction = '>';

  if (low > high) {
    printf("Error: invalid range\n");
    return;
  }

  if (direction == '>') {
    printf("Sorting in ascending order...\n");
  } else {
    printf("Sorting in descending order...\n");
  }

  for (i = low; i <= high; i++) {
    int pivot = arr[i];
    int pivot_index = i;

    for (j = i + 1; j <= high; j++) {
      if (arr[j] > pivot) {
        pivot_index++;
        swap(arr, pivot_index, j);
      }
    }

    if (pivot_index != i) {
      swap(arr, i, pivot_index);
    }
  }
}

int main() {
  int arr[SORT_MAX] = {3, 2, 1, 4, 5, 6, 7, 8};
  int n = sizeof(arr) / sizeof(arr[0]);

  srand(time(NULL));

  for (int i = 0; i < n; i++) {
    arr[i] = rand() % 10;
  }

  sort_irregular(arr, 0, n - 1);

  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }

  return 0;
}

void swap(int arr[], int i, int j) {
  int t = arr[i];
  arr[i] = arr[j];
  arr[j] = t;
}