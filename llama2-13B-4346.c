//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a function to sort an array of integers
void sortArray(int arr[], int low, int high) {
  // If the length of the array is 1 or less, return
  if (low > high) return;

  // Choose a pivot element
  int pivot = (low + high) / 2;

  // Partition the array into lesser and greater elements
  int i, j;
  for (i = low + 1, j = low; i <= high; i++, j++) {
    if (arr[i] < pivot) {
      swap(arr[i], arr[j]);
    }
  }

  // Recursively sort the lesser and greater elements
  sortArray(arr, low, j - 1);
  sortArray(arr, i + 1, high);
}

// A utility function to swap two elements in the array
void swap(int *a, int *b) {
  int temp = *a;
  *a = *b;
  *b = temp;
}

int main() {
  int arr[5] = {3, 1, 2, 6, 4};
  int n = sizeof(arr) / sizeof(arr[0]);

  // Print the unsorted array
  printf("Before sorting: \n");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  // Sort the array
  sortArray(arr, 0, n - 1);

  // Print the sorted array
  printf("After sorting: \n");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}