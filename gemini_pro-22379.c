//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: active
#include <stdio.h>
#include <stdlib.h>

// Define the maximum size of the array
#define MAX_SIZE 100

// Function to search for an element in an array using linear search
int linear_search(int arr[], int size, int target) {
  // Iterate over the array
  for (int i = 0; i < size; i++) {
    // Check if the current element is equal to the target
    if (arr[i] == target) {
      // Return the index of the element
      return i;
    }
  }

  // If the element is not found, return -1
  return -1;
}

// Function to search for an element in an array using binary search
int binary_search(int arr[], int size, int target) {
  // Set the lower and upper bounds of the search range
  int low = 0;
  int high = size - 1;

  // While the search range is valid
  while (low <= high) {
    // Calculate the midpoint of the search range
    int mid = (low + high) / 2;

    // Check if the element at the midpoint is equal to the target
    if (arr[mid] == target) {
      // Return the index of the element
      return mid;
    }

    // If the element at the midpoint is less than the target, update the lower bound
    else if (arr[mid] < target) {
      low = mid + 1;
    }

    // Otherwise, update the upper bound
    else {
      high = mid - 1;
    }
  }

  // If the element is not found, return -1
  return -1;
}

// Function to test the linear and binary search functions
void test_search_functions(int arr[], int size) {
  // Generate a random target element
  int target = rand() % size;

  // Print the target element
  printf("Searching for element %d in the array...\n", target);

  // Search for the element using linear search
  int linear_search_result = linear_search(arr, size, target);

  // Print the result of the linear search
  if (linear_search_result == -1) {
    printf("Element not found using linear search.\n");
  } else {
    printf("Element found at index %d using linear search.\n", linear_search_result);
  }

  // Search for the element using binary search
  int binary_search_result = binary_search(arr, size, target);

  // Print the result of the binary search
  if (binary_search_result == -1) {
    printf("Element not found using binary search.\n");
  } else {
    printf("Element found at index %d using binary search.\n", binary_search_result);
  }
}

// Main function
int main() {
  // Initialize the array with random values
  int arr[MAX_SIZE];
  for (int i = 0; i < MAX_SIZE; i++) {
    arr[i] = rand() % 100;
  }

  // Test the linear and binary search functions
  test_search_functions(arr, MAX_SIZE);

  return 0;
}