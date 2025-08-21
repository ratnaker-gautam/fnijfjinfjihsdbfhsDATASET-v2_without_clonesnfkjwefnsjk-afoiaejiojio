//Falcon2-11B DATASET v1.0 Category: Sorting ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1000

int compare(const void *a, const void *b) {
  return (*(int*)a - *(int*)b);
}

void merge(int* left, int* right, int* result, int left_size, int right_size) {
  int i = 0, j = 0, k = 0;

  while (i < left_size && j < right_size) {
    if (left[i] < right[j]) {
      result[k] = left[i];
      i++;
    } else {
      result[k] = right[j];
      j++;
    }
    k++;
  }

  while (i < left_size) {
    result[k] = left[i];
    i++;
    k++;
  }

  while (j < right_size) {
    result[k] = right[j];
    j++;
    k++;
  }
}

void merge_sort(int* arr, int size) {
  int* temp = malloc(size * sizeof(int));

  if (size < 2) {
    return;
  }

  int mid = size / 2;
  int* left = malloc(mid * sizeof(int));
  int* right = malloc((size - mid) * sizeof(int));

  for (int i = 0; i < mid; i++) {
    left[i] = arr[i];
  }
  for (int i = mid; i < size; i++) {
    right[i - mid] = arr[i];
  }

  qsort(left, mid, sizeof(int), compare);
  qsort(right, (size - mid), sizeof(int), compare);

  merge(left, right, temp, mid, (size - mid));
  free(left);
  free(right);

  for (int i = 0; i < size; i++) {
    arr[i] = temp[i];
  }
  free(temp);
}

void printArray(int* arr, int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

int main() {
  int arr[MAX];
  srand(time(NULL));

  for (int i = 0; i < MAX; i++) {
    arr[i] = rand() % 1000;
  }

  printArray(arr, MAX);
  merge_sort(arr, MAX);
  printArray(arr, MAX);

  return 0;
}