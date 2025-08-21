//Falcon2-11B DATASET v1.0 Category: Sorting ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int compare(const void * a, const void * b) {
  return (*(int*)b - *(int*)a);
}

void swap(int *a, int *b) {
  int temp = *a;
  *a = *b;
  *b = temp;
}

void bubble_sort(int arr[], int size) {
  int i, j;
  for (i = 0; i < size - 1; i++) {
    for (j = 0; j < size - i - 1; j++) {
      if (arr[j] > arr[j + 1]) {
        swap(&arr[j], &arr[j + 1]);
      }
    }
  }
}

void insertion_sort(int arr[], int size) {
  int i, j, key;
  for (i = 0; i < size; i++) {
    key = arr[i];
    j = i - 1;
    while (j >= 0 && arr[j] > key) {
      arr[j + 1] = arr[j];
      j = j - 1;
    }
    arr[j + 1] = key;
  }
}

void selection_sort(int arr[], int size) {
  int i, j, min_idx;
  for (i = 0; i < size - 1; i++) {
    min_idx = i;
    for (j = i + 1; j < size; j++) {
      if (arr[j] < arr[min_idx]) {
        min_idx = j;
      }
    }
    swap(&arr[min_idx], &arr[i]);
  }
}

void quick_sort(int arr[], int left, int right) {
  int i, j, pivot;
  if (left < right) {
    pivot = partition(arr, left, right);
    quick_sort(arr, left, pivot - 1);
    quick_sort(arr, pivot + 1, right);
  }
}

int partition(int arr[], int left, int right) {
  int i = left, j = right;
  int pivot = arr[(left + right) / 2];
  while (i <= j) {
    while (arr[i] < pivot) {
      i++;
    }
    while (arr[j] > pivot) {
      j--;
    }
    if (i <= j) {
      swap(&arr[i], &arr[j]);
      i++;
      j--;
    }
  }
  return j;
}

void shell_sort(int arr[], int size) {
  int gap, i, j, temp;
  for (gap = size / 2; gap > 0; gap /= 2) {
    for (i = gap; i < size; i++) {
      temp = arr[i];
      j = i;
      while (j >= gap && arr[j - gap] > temp) {
        arr[j] = arr[j - gap];
        j -= gap;
      }
      arr[j] = temp;
    }
  }
}

void merge_sort(int arr[], int left, int right) {
  if (left < right) {
    int mid = (left + right) / 2;
    merge_sort(arr, left, mid);
    merge_sort(arr, mid + 1, right);
    merge(arr, left, mid, right);
  }
}

void merge(int arr[], int left, int mid, int right) {
  int i, j, k;
  int temp[right - left + 1];
  int l = left, r = mid + 1;
  int m = 0;
  while (l <= mid && r <= right) {
    if (arr[l] <= arr[r]) {
      temp[m] = arr[l];
      l++;
      m++;
    } else {
      temp[m] = arr[r];
      r++;
      m++;
    }
  }
  while (l <= mid) {
    temp[m] = arr[l];
    l++;
    m++;
  }
  while (r <= right) {
    temp[m] = arr[r];
    r++;
    m++;
  }
  i = left;
  j = 0;
  k = left;
  while (i <= mid && j < right - left + 1) {
    arr[k] = temp[j];
    j++;
    k++;
    i++;
  }
  for (; j < right - left + 1; j++, k++) {
    arr[k] = temp[j];
  }
}

void heap_sort(int arr[], int size) {
  int i, j, temp;
  for (i = size / 2 - 1; i >= 0; i--) {
    heapify(arr, size, i);
  }
  for (i = size - 1; i >= 0; i--) {
    temp = arr[0];
    arr[0] = arr[i];
    arr[i] = temp;
    heapify(arr, i, 0);
  }
}

void heapify(int arr[], int size, int i) {
  int largest;
  int left = 2 * i + 1;
  int right = 2 * i + 2;
  if (left < size && arr[left] > arr[i]) {
    largest = left;
  } else {
    largest = i;
  }
  if (right < size && arr[right] > arr[largest]) {
    largest = right;
  }
  if (largest!= i) {
    swap(&arr[i], &arr[largest]);
    heapify(arr, size, largest);
  }
}

int main() {
  int size = 10;
  srand(time(0));
  int arr[size];
  for (int i = 0; i < size; i++) {
    arr[i] = rand() % 100;
  }
  printf("Unsorted array: ");
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  bubble_sort(arr, size);
  printf("Sorted array using Bubble Sort: ");
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  insertion_sort(arr, size);
  printf("Sorted array using Insertion Sort: ");
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  selection_sort(arr, size);
  printf("Sorted array using Selection Sort: ");
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  quick_sort(arr, 0, size - 1);
  printf("Sorted array using Quick Sort: ");
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  shell_sort(arr, size);
  printf("Sorted array using Shell Sort: ");
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  merge_sort(arr, 0, size - 1);
  printf("Sorted array using Merge Sort: ");
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  heap_sort(arr, size);
  printf("Sorted array using Heap Sort: ");
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}