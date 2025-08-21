//Code Llama-13B DATASET v1.0 Category: Sorting ; Style: optimized
// Sorting Example Program

#include <stdio.h>

int main() {
  int arr[] = {5, 2, 8, 3, 1, 6, 4};
  int n = sizeof(arr) / sizeof(arr[0]);

  // Bubble Sort
  for (int i = 0; i < n - 1; i++) {
    for (int j = 0; j < n - i - 1; j++) {
      if (arr[j] > arr[j + 1]) {
        int temp = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = temp;
      }
    }
  }

  // Selection Sort
  for (int i = 0; i < n - 1; i++) {
    int min_idx = i;
    for (int j = i + 1; j < n; j++) {
      if (arr[j] < arr[min_idx]) {
        min_idx = j;
      }
    }
    int temp = arr[i];
    arr[i] = arr[min_idx];
    arr[min_idx] = temp;
  }

  // Insertion Sort
  for (int i = 1; i < n; i++) {
    int key = arr[i];
    int j = i - 1;
    while (j >= 0 && arr[j] > key) {
      arr[j + 1] = arr[j];
      j--;
    }
    arr[j + 1] = key;
  }

  // Merge Sort
  int* merge_sort(int* arr, int left, int right) {
    if (left < right) {
      int mid = (left + right) / 2;
      merge_sort(arr, left, mid);
      merge_sort(arr, mid + 1, right);
      merge(arr, left, mid, right);
    }
  }

  int* merge(int* arr, int left, int mid, int right) {
    int* left_arr = (int*)malloc(sizeof(int) * (mid - left + 1));
    int* right_arr = (int*)malloc(sizeof(int) * (right - mid));
    int i, j, k;

    for (i = 0; i < mid - left + 1; i++) {
      left_arr[i] = arr[left + i];
    }

    for (j = 0; j < right - mid; j++) {
      right_arr[j] = arr[mid + 1 + j];
    }

    i = 0;
    j = 0;
    k = left;

    while (i < mid - left + 1 && j < right - mid) {
      if (left_arr[i] <= right_arr[j]) {
        arr[k] = left_arr[i];
        i++;
      } else {
        arr[k] = right_arr[j];
        j++;
      }
      k++;
    }

    while (i < mid - left + 1) {
      arr[k] = left_arr[i];
      i++;
      k++;
    }

    while (j < right - mid) {
      arr[k] = right_arr[j];
      j++;
      k++;
    }

    free(left_arr);
    free(right_arr);
  }

  // Quick Sort
  int partition(int* arr, int left, int right) {
    int pivot = arr[right];
    int i = left - 1;

    for (int j = left; j < right - 1; j++) {
      if (arr[j] <= pivot) {
        i++;
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
      }
    }

    int temp = arr[i + 1];
    arr[i + 1] = arr[right];
    arr[right] = temp;

    return i + 1;
  }

  void quick_sort(int* arr, int left, int right) {
    if (left < right) {
      int pivot = partition(arr, left, right);
      quick_sort(arr, left, pivot - 1);
      quick_sort(arr, pivot + 1, right);
    }
  }

  // Heap Sort
  void heapify(int* arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest]) {
      largest = left;
    }

    if (right < n && arr[right] > arr[largest]) {
      largest = right;
    }

    if (largest != i) {
      int temp = arr[i];
      arr[i] = arr[largest];
      arr[largest] = temp;

      heapify(arr, n, largest);
    }
  }

  void heap_sort(int* arr, int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
      heapify(arr, n, i);
    }

    for (int i = n - 1; i >= 0; i--) {
      int temp = arr[0];
      arr[0] = arr[i];
      arr[i] = temp;

      heapify(arr, i, 0);
    }
  }

  // Print the sorted array
  printf("Sorted array: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}