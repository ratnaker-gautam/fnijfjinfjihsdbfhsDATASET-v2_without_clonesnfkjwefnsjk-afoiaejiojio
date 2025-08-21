//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SORT_COLORS "rainbow"
#define SORT_ANIMALS "menagerie"

void sortColors(int *arr, int size) {
  int i, j, temp;
  for (i = 0; i < size - 1; i++) {
    for (j = i + 1; j < size; j++) {
      if (arr[i] > arr[j]) {
        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
      }
    }
  }
}

void sortAnimals(int *arr, int size) {
  int i, j, temp;
  for (i = 0; i < size - 1; i++) {
    for (j = i + 1; j < size; j++) {
      if (arr[i] > arr[j]) {
        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
      }
    }
  }
}

int main() {
  int arr[10] = {42, 21, 13, 7, 6, 5, 3, 2, 1};
  int size = sizeof(arr) / sizeof(arr[0]);

  printf("Before sorting:\n");
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  sortColors(arr, size);
  sortAnimals(arr, size);

  printf("After sorting:\n");
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}