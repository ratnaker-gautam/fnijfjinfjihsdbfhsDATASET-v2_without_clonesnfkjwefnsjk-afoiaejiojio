//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: recursive
#include <stdio.h>

// Declare a function to sort an array of integers
void sortArray(int arr[], int low, int high) {
  // Base case: if the length of the array is 1 or less, return
  if (low >= high) return;

  // Find the middle index of the array
  int mid = (low + high) / 2;

  // Recursively sort the left and right sides of the array
  sortArray(arr, low, mid);
  sortArray(arr, mid + 1, high);

  // Merge the sorted left and right sides of the array
  merge(arr, low, mid, high);
}

// Declare a function to merge two sorted arrays
void merge(int arr[], int low, int mid, int high) {
  int left[high - low + 1];
  int right[high - low + 1];
  int i, j, k;

  // Initialize the left and right arrays
  for (i = low; i <= mid; i++) {
    left[i - low] = arr[i];
  }
  for (j = mid + 1; j <= high; j++) {
    right[j - mid] = arr[j];
  }

  // Merge the two arrays
  k = low;
  while (i <= mid && j <= high) {
    if (left[i - low] <= right[j - mid]) {
      arr[k] = left[i - low];
    } else {
      arr[k] = right[j - mid];
    }
    k++;
    i++;
    j++;
  }

  // Copy remaining elements from the left and right arrays
  while (i <= mid) {
    arr[k] = left[i - low];
    k++;
    i++;
  }
  while (j <= high) {
    arr[k] = right[j - mid];
    k++;
    j++;
  }
}

// Example usage:
int main() {
  int arr[5] = {4, 2, 1, 3, 5};
  int n = sizeof(arr) / sizeof(arr[0]);
  sortArray(arr, 0, n - 1);
  printf("Sorted array: \n");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  return 0;
}