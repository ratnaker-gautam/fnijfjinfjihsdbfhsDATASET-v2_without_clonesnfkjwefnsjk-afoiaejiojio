//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAGIC_NUMBER 7

void sort_array(int arr[], int low, int high) {
  int i, j, pivot;

  if (low < high) {
    pivot = partition(arr, low, high);
    sort_array(arr, low, pivot - 1);
    sort_array(arr, pivot + 1, high);
  }
}

int partition(int arr[], int low, int high) {
  int pivot = arr[low];
  int i, j;

  for (i = low + 1; i <= high; i++) {
    if (arr[i] < pivot) {
      swap(arr, i, low);
      low++;
    }
  }

  swap(arr, high, low - 1);
  return low;
}

void swap(int arr[], int i, int j) {
  int temp = arr[i];
  arr[i] = arr[j];
  arr[j] = temp;
}

int main() {
  int arr[MAGIC_NUMBER] = {3, 6, 1, 8, 2, 4, 9, 5};
  int i, j;

  srand(time(NULL));

  for (i = 0; i < MAGIC_NUMBER; i++) {
    arr[i] = rand() % MAGIC_NUMBER;
  }

  printf("Before Sorting: ");
  for (i = 0; i < MAGIC_NUMBER; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  sort_array(arr, 0, MAGIC_NUMBER - 1);

  printf("After Sorting: ");
  for (i = 0; i < MAGIC_NUMBER; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}