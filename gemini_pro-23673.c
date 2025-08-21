//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to search for a target element in an array using linear search
int linear_search(int *arr, int size, int target) {
  // Iterate over the array
  for (int i = 0; i < size; i++) {
    // Check if the current element is the target element
    if (arr[i] == target) {
      // Return the index of the target element
      return i;
    }
  }

  // If the target element is not found, return -1
  return -1;
}

// Function to search for a target element in an array using binary search
int binary_search(int *arr, int size, int target) {
  // Set the lower and upper limits of the search range
  int low = 0;
  int high = size - 1;

  // Repeat until the search range is exhausted
  while (low <= high) {
    // Calculate the midpoint of the search range
    int mid = (low + high) / 2;

    // Check if the target element is at the midpoint
    if (arr[mid] == target) {
      // Return the index of the target element
      return mid;
    }

    // If the target element is less than the midpoint, search the lower half of the array
    else if (arr[mid] > target) {
      high = mid - 1;
    }

    // Otherwise, search the upper half of the array
    else {
      low = mid + 1;
    }
  }

  // If the target element is not found, return -1
  return -1;
}

// Function to print an array
void print_array(int *arr, int size) {
  // Iterate over the array
  for (int i = 0; i < size; i++) {
    // Print the current element
    printf("%d ", arr[i]);
  }

  // Print a newline
  printf("\n");
}

// Function to test the search algorithms
void test_search_algorithms() {
  // Create an array
  int arr[] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
  int size = sizeof(arr) / sizeof(arr[0]);

  // Search for a target element using linear search
  int target = 13;
  int index = linear_search(arr, size, target);

  // Print the result of the linear search
  printf("Linear search: ");
  if (index != -1) {
    printf("Target element found at index %d.\n", index);
  } else {
    printf("Target element not found.\n");
  }

  // Search for the same target element using binary search
  index = binary_search(arr, size, target);

  // Print the result of the binary search
  printf("Binary search: ");
  if (index != -1) {
    printf("Target element found at index %d.\n", index);
  } else {
    printf("Target element not found.\n");
  }
}

// Main function
int main() {
  // Test the search algorithms
  test_search_algorithms();

  return 0;
}