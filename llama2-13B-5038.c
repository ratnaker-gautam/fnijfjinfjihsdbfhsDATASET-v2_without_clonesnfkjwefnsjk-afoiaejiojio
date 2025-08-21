//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SORT_MAX 100
#define SORT_MIN 0

void sort_array(int arr[SORT_MAX], int low, int high) {
  int mid, pivot, i, j, temp;

  if (low < high) {
    mid = (low + high) / 2;
    pivot = arr[mid];
    i = low;
    j = high;

    while (i < j) {
      if (arr[i] <= pivot) {
        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
        i++;
        j--;
      }
    }

    if (i < j) {
      sort_array(arr, low, i - 1);
      sort_array(arr, j + 1, high);
    }
  }
}

int main() {
  int arr[SORT_MAX] = {5, 2, 8, 3, 1, 6, 4};
  int n = sizeof(arr) / sizeof(arr[0]);

  printf("Before sorting: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  sort_array(arr, SORT_MIN, n - 1);

  printf("After sorting: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}