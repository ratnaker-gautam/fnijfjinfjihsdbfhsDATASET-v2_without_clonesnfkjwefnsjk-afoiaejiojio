//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: active
#include <stdio.h>
#include <stdlib.h>

// Function to sort an array of integers in ascending order
void sortArray(int arr[], int len) {
  int i, j, temp;

  // Base case: If the length of the array is 1 or less, return
  if (len <= 1) {
    return;
  }

  // Select a pivot element from the array
  int pivot = arr[len / 2];

  // Partition the array into two parts: elements less than the pivot and
  // elements greater than the pivot
  for (i = 0; i < len; i++) {
    if (arr[i] < pivot) {
      // Element is less than the pivot, so place it in the left partition
      swap(arr[i], arr[i + (len - i) / 2]);
    } else {
      // Element is greater than the pivot, so place it in the right partition
      swap(arr[i + (len - i) / 2], arr[i]);
    }
  }

  // Recursively sort the left and right partitions
  sortArray(arr, len / 2);
  sortArray(arr + len / 2, len - len / 2);
}

// Utility function to swap two elements in the array
void swap(int *a, int *b) {
  int temp = *a;
  *a = *b;
  *b = temp;
}

int main() {
  int arr[5] = {4, 2, 7, 1, 3};
  int len = sizeof(arr) / sizeof(arr[0]);

  // Sort the array in ascending order
  sortArray(arr, len);

  // Print the sorted array
  printf("Sorted array: ");
  for (int i = 0; i < len; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}