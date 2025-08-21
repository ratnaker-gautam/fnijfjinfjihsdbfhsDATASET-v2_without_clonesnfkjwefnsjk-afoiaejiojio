//Code Llama-13B DATASET v1.0 Category: Searching algorithm ; Style: complete
/*
 * Searching Algorithm Example Program
 */

#include <stdio.h>
#include <stdlib.h>

// Function Declarations
int linearSearch(int arr[], int n, int x);
int binarySearch(int arr[], int n, int x);

// Main Function
int main() {
  int arr[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
  int n = 10;
  int x = 5;

  int index = linearSearch(arr, n, x);
  if (index != -1) {
    printf("Element found at index %d in linear search.\n", index);
  } else {
    printf("Element not found in linear search.\n");
  }

  index = binarySearch(arr, n, x);
  if (index != -1) {
    printf("Element found at index %d in binary search.\n", index);
  } else {
    printf("Element not found in binary search.\n");
  }

  return 0;
}

// Linear Search Function
int linearSearch(int arr[], int n, int x) {
  for (int i = 0; i < n; i++) {
    if (arr[i] == x) {
      return i;
    }
  }
  return -1;
}

// Binary Search Function
int binarySearch(int arr[], int n, int x) {
  int l = 0;
  int r = n - 1;

  while (l <= r) {
    int m = l + (r - l) / 2;
    if (arr[m] == x) {
      return m;
    } else if (arr[m] < x) {
      l = m + 1;
    } else {
      r = m - 1;
    }
  }
  return -1;
}