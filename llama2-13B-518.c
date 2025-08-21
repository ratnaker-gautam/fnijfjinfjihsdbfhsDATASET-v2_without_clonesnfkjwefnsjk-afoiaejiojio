//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ARRAY_SIZE 100
#define MAX_SEARCH_VALUE 1000

// Function to search an element in an array
int search_element(int arr[], int size, int target) {
  int mid, found = 0;

  // Initialize the middle index of the array
  mid = size / 2;

  // Keep dividing the array in half until the element is found or the
  // middle index is 0
  while (mid > 0 && found == 0) {
    if (target == arr[mid]) {
      found = 1;
      // If the element is found, return the index
      return mid;
    } else if (target < arr[mid]) {
      // If the element is not found in the first half, search the
      // second half
      mid = (size / 2) - 1;
    } else {
      // If the element is not found in the second half, it must be
      // in the first half, so return the index
      return mid;
    }
  }

  // If the element is not found in the array, return -1
  return -1;
}

int main() {
  int arr[MAX_ARRAY_SIZE] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
  int size = sizeof(arr) / sizeof(arr[0]);
  int target = 5;

  // Generate a random array
  srand(time(NULL));
  for (int i = 0; i < size; i++) {
    arr[i] = rand() % 10;
  }

  // Search the element
  int index = search_element(arr, size, target);

  // Print the result
  if (index != -1) {
    printf("The element %d is found at index %d\n", target, index);
  } else {
    printf("The element %d is not found in the array\n", target);
  }

  return 0;
}