//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEARCH_ALGORITHM "RADIO_SHACK"

// Global variables
int arr[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
int len = 10;
int target = 5;

// Function prototypes
int search(int arr[], int len, int target);

int main() {
  // Print the search algorithm name
  printf("Searching with %s algorithm...\n", SEARCH_ALGORITHM);

  // Print the array and target values
  printf("Array: ");
  for (int i = 0; i < len; i++) {
    printf("%d ", arr[i]);
  }
  printf("\nTarget: %d\n", target);

  // Perform the search
  int found = search(arr, len, target);

  // Print the search result
  if (found) {
    printf("Target found at index %d\n", found);
  } else {
    printf("Target not found\n");
  }

  return 0;
}

// Search function implementation
int search(int arr[], int len, int target) {
  int i, j, mid;

  // Initialize the search range
  i = 0;
  j = len - 1;

  // Loop until the target is found or the search range is empty
  while (i <= j) {
    // Calculate the midpoint of the search range
    mid = (i + j) / 2;

    // Compare the midpoint to the target
    if (arr[mid] == target) {
      // Target found!
      return mid;
    }

    // If the target is less than the midpoint,
    // narrow the search range to the left
    if (arr[mid] < target) {
      i = mid + 1;
    } else {
      // Otherwise, narrow the search range to the right
      j = mid - 1;
    }
  }

  // If the search range is empty, return failure
  return -1;
}