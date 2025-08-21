//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// Function to sort an array of integers using recursive mergesort
void mergeSort(int arr[], int left, int right) {
  // Base case: If only one element, do nothing
  if (left >= right) return;

  // Divide the array into two halves
  int mid = (left + right) / 2;

  // Recursively sort the two halves
  mergeSort(arr, left, mid);
  mergeSort(arr, mid + 1, right);

  // Merge the two sorted halves
  merge(arr, left, mid, right);
}

// Function to merge two sorted arrays
void merge(int arr[], int left, int mid, int right) {
  int leftSize = mid - left + 1;
  int rightSize = right - mid;
  int result[leftSize + rightSize];
  int i, j, k;

  // Merge the two arrays
  for (i = 0; i < leftSize; i++) {
    result[i] = arr[left + i];
  }
  for (j = 0; j < rightSize; j++) {
    result[i + j] = arr[mid + j];
  }

  // Combine the two arrays
  for (k = 0; k < leftSize + rightSize; k++) {
    arr[k] = result[k];
  }
}

int main() {
  int arr[5] = {3, 2, 1, 4, 5};
  int n = sizeof(arr) / sizeof(arr[0]);

  // Recursively sort the array
  mergeSort(arr, 0, n - 1);

  // Print the sorted array
  printf("Sorted array: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}