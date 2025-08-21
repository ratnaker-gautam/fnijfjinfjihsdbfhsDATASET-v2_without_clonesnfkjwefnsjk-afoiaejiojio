//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Function to search an element in an array
int search(int arr[], int size, int target) {
  int low = 0;
  int high = size - 1;

  // While both low and high are less than or equal to size - 1
  while (low <= high) {
    // Calculate the middle index
    int mid = (low + high) / 2;

    // Compare the middle element with the target
    if (arr[mid] == target) {
      // Found the element!
      return mid;
    }

    // If the target is less than the middle element, search the lower half
    if (arr[mid] < target) {
      low = mid + 1;
    } else {
      // The target is greater than the middle element, search the upper half
      high = mid - 1;
    }
  }

  // If we reach here, the element was not found
  return -1;
}

int main() {
  // Generate a random array of integers
  int arr[ARRAY_SIZE] = {34, 21, 19, 78, 42, 65, 27, 82, 31, 91};

  // Generate a random target element
  int target = 48;

  // Search the element in the array
  int index = search(arr, ARRAY_SIZE, target);

  // Print the result
  if (index != -1) {
    printf("Element found at index %d\n", index);
  } else {
    printf("Element not found\n");
  }

  return 0;
}