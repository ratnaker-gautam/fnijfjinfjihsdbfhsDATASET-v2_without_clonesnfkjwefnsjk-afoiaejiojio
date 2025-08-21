//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>

#define MAP_FAILED 1
#define SIZE 100
#define SWAP(a, b) { int temp = a; a = b; b = temp; }

void insertion_sort(int arr[], int low, int high) {
  int i, j, temp;
  for (i = low + 1; i <= high; i++) {
    for (j = low; j < i; j++) {
      if (arr[j] > arr[i]) {
        SWAP(arr[j], arr[i]);
      }
    }
  }
}

void selection_sort(int arr[], int low, int high) {
  int i, j, min_idx, temp;
  for (i = low + 1; i <= high; i++) {
    min_idx = i;
    for (j = low; j < i; j++) {
      if (arr[j] < arr[min_idx]) {
        min_idx = j;
      }
    }
    SWAP(arr[min_idx], arr[i]);
  }
}

void bubble_sort(int arr[], int low, int high) {
  int i, j, temp;
  for (i = low; i <= high; i++) {
    for (j = low; j < high; j++) {
      if (arr[j] > arr[j + 1]) {
        SWAP(arr[j], arr[j + 1]);
      }
    }
  }
}

void quick_sort(int arr[], int low, int high) {
  int i, j, pivot, temp;
  if (low < high) {
    pivot = partition(arr, low, high);
    quick_sort(arr, low, pivot - 1);
    quick_sort(arr, pivot + 1, high);
  }
}

int partition(int arr[], int low, int high) {
  int pivot = arr[low];
  int i, j;
  for (i = low + 1; i <= high; i++) {
    if (arr[i] < pivot) {
      j = i - 1;
      while (j >= low && arr[j] >= pivot) {
        arr[j + 1] = arr[j];
        j--;
      }
      arr[j + 1] = pivot;
    }
  }
  return pivot;
}

int main() {
  int arr[SIZE] = {5, 2, 8, 3, 1, 6, 4};
  int low = 0;
  int high = sizeof(arr) / sizeof(arr[0]) - 1;

  clock_t start, end;
  double time_taken;

  start = clock();
  bubble_sort(arr, low, high);
  end = clock();
  time_taken = (double)(end - start) / CLOCKS_PER_SEC;

  printf("Bubble Sort Time: %f seconds\n", time_taken);

  start = clock();
  selection_sort(arr, low, high);
  end = clock();
  time_taken = (double)(end - start) / CLOCKS_PER_SEC;

  printf("Selection Sort Time: %f seconds\n", time_taken);

  start = clock();
  insertion_sort(arr, low, high);
  end = clock();
  time_taken = (double)(end - start) / CLOCKS_PER_SEC;

  printf("Insertion Sort Time: %f seconds\n", time_taken);

  start = clock();
  quick_sort(arr, low, high);
  end = clock();
  time_taken = (double)(end - start) / CLOCKS_PER_SEC;

  printf("Quick Sort Time: %f seconds\n", time_taken);

  return 0;
}