//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// A recursive function to sort an array of integers
void sortArrayRecursive(int arr[], int low, int high) {
  // Base case: If the length of the array is 1 or less, return
  if (low >= high) return;

  // Find the middle index of the array
  int mid = (low + high) / 2;

  // Recursively sort the left and right halves of the array
  sortArrayRecursive(arr, low, mid);
  sortArrayRecursive(arr, mid + 1, high);

  // Merge the sorted left and right halves into a single sorted array
  merge(arr, low, mid, high);
}

// A recursive function to merge two sorted halves of an array
void merge(int arr[], int low, int mid, int high) {
  int leftSize = mid - low + 1;
  int rightSize = high - mid;
  int leftIndex = low;
  int rightIndex = mid;
  int resultIndex = low;

  // Merge the two sorted halves into a single sorted array
  while (leftSize > 0 && rightSize > 0) {
    if (arr[leftIndex] <= arr[rightIndex]) {
      arr[resultIndex++] = arr[leftIndex++];
    } else {
      arr[resultIndex++] = arr[rightIndex++];
    }
    leftSize--;
    rightSize--;
  }

  // Copy any remaining elements from the left or right halves
  while (leftSize > 0) {
    arr[resultIndex++] = arr[leftIndex++];
    leftSize--;
  }
  while (rightSize > 0) {
    arr[resultIndex++] = arr[rightIndex++];
    rightSize--;
  }
}

int main() {
  int arr[5] = { 3, 1, 4, 1, 5 };
  int n = sizeof(arr) / sizeof(arr[0]);

  // Sort the array using the recursive sort function
  sortArrayRecursive(arr, 0, n - 1);

  // Print the sorted array
  printf("Sorted array: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}