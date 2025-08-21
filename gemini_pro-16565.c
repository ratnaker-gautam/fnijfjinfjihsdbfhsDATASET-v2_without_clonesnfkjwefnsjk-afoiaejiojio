//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

int main() {
  // Create an array of random numbers
  int *array = malloc(ARRAY_SIZE * sizeof(int));
  for (int i = 0; i < ARRAY_SIZE; i++) {
    array[i] = rand();
  }

  // Benchmark different sorting algorithms
  clock_t start, end;
  double time_taken;

  // Bubble Sort
  start = clock();
  for (int i = 0; i < ARRAY_SIZE - 1; i++) {
    for (int j = 0; j < ARRAY_SIZE - i - 1; j++) {
      if (array[j] > array[j + 1]) {
        int temp = array[j];
        array[j] = array[j + 1];
        array[j + 1] = temp;
      }
    }
  }
  end = clock();
  time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
  printf("Bubble Sort: %f seconds\n", time_taken);

  // Insertion Sort
  start = clock();
  for (int i = 1; i < ARRAY_SIZE; i++) {
    int key = array[i];
    int j = i - 1;
    while (j >= 0 && array[j] > key) {
      array[j + 1] = array[j];
      j--;
    }
    array[j + 1] = key;
  }
  end = clock();
  time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
  printf("Insertion Sort: %f seconds\n", time_taken);

  // Selection Sort
  start = clock();
  for (int i = 0; i < ARRAY_SIZE - 1; i++) {
    int min_idx = i;
    for (int j = i + 1; j < ARRAY_SIZE; j++) {
      if (array[j] < array[min_idx]) {
        min_idx = j;
      }
    }
    int temp = array[min_idx];
    array[min_idx] = array[i];
    array[i] = temp;
  }
  end = clock();
  time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
  printf("Selection Sort: %f seconds\n", time_taken);

  // Quick Sort
  start = clock();
  quick_sort(array, 0, ARRAY_SIZE - 1);
  end = clock();
  time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
  printf("Quick Sort: %f seconds\n", time_taken);

  // Merge Sort
  start = clock();
  merge_sort(array, 0, ARRAY_SIZE - 1);
  end = clock();
  time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
  printf("Merge Sort: %f seconds\n", time_taken);

  // Radix Sort
  start = clock();
  radix_sort(array, ARRAY_SIZE);
  end = clock();
  time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
  printf("Radix Sort: %f seconds\n", time_taken);

  // Free the allocated memory
  free(array);

  return 0;
}

void quick_sort(int *array, int left, int right) {
  if (left < right) {
    int pivot = array[right];
    int i = left - 1;
    for (int j = left; j < right; j++) {
      if (array[j] < pivot) {
        i++;
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
      }
    }
    int temp = array[i + 1];
    array[i + 1] = array[right];
    array[right] = temp;
    quick_sort(array, left, i);
    quick_sort(array, i + 2, right);
  }
}

void merge_sort(int *array, int left, int right) {
  if (left < right) {
    int mid = (left + right) / 2;
    merge_sort(array, left, mid);
    merge_sort(array, mid + 1, right);
    merge(array, left, mid, right);
  }
}

void merge(int *array, int left, int mid, int right) {
  int i = left;
  int j = mid + 1;
  int k = 0;
  int *temp = malloc((right - left + 1) * sizeof(int));
  while (i <= mid && j <= right) {
    if (array[i] < array[j]) {
      temp[k] = array[i];
      i++;
    } else {
      temp[k] = array[j];
      j++;
    }
    k++;
  }
  while (i <= mid) {
    temp[k] = array[i];
    i++;
    k++;
  }
  while (j <= right) {
    temp[k] = array[j];
    j++;
    k++;
  }
  for (i = left; i <= right; i++) {
    array[i] = temp[i - left];
  }
  free(temp);
}

void radix_sort(int *array, int size) {
  int max = array[0];
  for (int i = 1; i < size; i++) {
    if (array[i] > max) {
      max = array[i];
    }
  }
  int exp = 1;
  while (max / exp > 0) {
    counting_sort(array, size, exp);
    exp *= 10;
  }
}

void counting_sort(int *array, int size, int exp) {
  int output[size];
  int count[10] = {0};
  for (int i = 0; i < size; i++) {
    count[(array[i] / exp) % 10]++;
  }
  for (int i = 1; i < 10; i++) {
    count[i] += count[i - 1];
  }
  for (int i = size - 1; i >= 0; i--) {
    output[count[(array[i] / exp) % 10] - 1] = array[i];
    count[(array[i] / exp) % 10]--;
  }
  for (int i = 0; i < size; i++) {
    array[i] = output[i];
  }
}