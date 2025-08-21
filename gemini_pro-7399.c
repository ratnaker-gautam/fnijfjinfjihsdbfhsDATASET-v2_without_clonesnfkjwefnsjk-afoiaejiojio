//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum size of the array
#define MAX_SIZE 100

// Define the search function
int search(int *arr, int size, int target) {
  // Initialize the left and right pointers
  int left = 0;
  int right = size - 1;

  // While the left pointer is less than or equal to the right pointer
  while (left <= right) {
    // Calculate the middle index
    int middle = (left + right) / 2;

    // If the element at the middle index is equal to the target
    if (arr[middle] == target) {
      // Return the middle index
      return middle;
    }
    // If the element at the middle index is less than the target
    else if (arr[middle] < target) {
      // Set the left pointer to the middle index plus 1
      left = middle + 1;
    }
    // If the element at the middle index is greater than the target
    else {
      // Set the right pointer to the middle index minus 1
      right = middle - 1;
    }
  }

  // If the target is not found
  return -1;
}

// Define the main function
int main() {
  // Initialize the array
  int arr[MAX_SIZE];

  // Generate random numbers for the array
  for (int i = 0; i < MAX_SIZE; i++) {
    arr[i] = rand() % 100;
  }

  // Print the array
  printf("Array: ");
  for (int i = 0; i < MAX_SIZE; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  // Get the target value from the user
  int target;
  printf("Enter the target value: ");
  scanf("%d", &target);

  // Search for the target value
  int index = search(arr, MAX_SIZE, target);

  // Print the result
  if (index == -1) {
    printf("Target not found.\n");
  } else {
    printf("Target found at index %d.\n", index);
  }

  return 0;
}