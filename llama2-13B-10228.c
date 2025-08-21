//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to sort an array of integers
void sort_int_array(int arr[], int low, int high) {
  int i, j, temp;

  // Base case: If the length of the array is 1 or less, return
  if (low >= high) return;

  // Select a pivot element from the array
  int pivot = arr[low];

  // Partition the array into two subarrays: elements less than pivot and elements greater than pivot
  for (i = low + 1; i <= high; i++) {
    if (arr[i] < pivot) {
      // Move elements less than pivot to the left of the pivot
      swap(arr[i], arr[low]);
      low++;
    }
  }

  // Recursively sort the two subarrays
  sort_int_array(arr, low, high - low);
  sort_int_array(arr + low, low, high);
}

// Function to swap two elements in an array
void swap(int arr[], int i, int j) {
  int temp = arr[i];
  arr[i] = arr[j];
  arr[j] = temp;
}

int main() {
  int arr[5] = { 4, 2, 7, 1, 3 };
  int n = sizeof(arr) / sizeof(arr[0]);

  // Print the original array
  printf("Original array: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  // Sort the array
  sort_int_array(arr, 0, n - 1);

  // Print the sorted array
  printf("Sorted array: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}