//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

// Define the maximum size of the array
#define MAX_SIZE 100

// Function to search for an element in an array using linear search
int linear_search(int arr[], int n, int target) {
  for (int i = 0; i < n; i++) {
    if (arr[i] == target) {
      return i;
    }
  }
  return -1;
}

// Function to search for an element in an array using binary search (recursive)
int binary_search_recursive(int arr[], int low, int high, int target) {
  if (low > high) {
    return -1;
  }

  int mid = (low + high) / 2;
  if (arr[mid] == target) {
    return mid;
  } else if (arr[mid] < target) {
    return binary_search_recursive(arr, mid + 1, high, target);
  } else {
    return binary_search_recursive(arr, low, mid - 1, target);
  }
}

// Function to search for an element in an array using binary search (iterative)
int binary_search_iterative(int arr[], int n, int target) {
  int low = 0;
  int high = n - 1;

  while (low <= high) {
    int mid = (low + high) / 2;
    if (arr[mid] == target) {
      return mid;
    } else if (arr[mid] < target) {
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }

  return -1;
}

// Function to search for an element in an array using interpolation search
int interpolation_search(int arr[], int n, int target) {
  int low = 0;
  int high = n - 1;

  while (low <= high) {
    // Calculate the interpolation index
    int pos = low + (((target - arr[low]) * (high - low)) / (arr[high] - arr[low]));

    if (arr[pos] == target) {
      return pos;
    } else if (arr[pos] < target) {
      low = pos + 1;
    } else {
      high = pos - 1;
    }
  }

  return -1;
}

// Function to print an array
void print_array(int arr[], int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

int main() {
  // Create an array of integers
  int arr[] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
  int n = sizeof(arr) / sizeof(arr[0]);

  // Print the original array
  printf("Original array: ");
  print_array(arr, n);

  // Search for an element using linear search
  int target = 13;
  int index = linear_search(arr, n, target);
  if (index != -1) {
    printf("Element %d found at index %d using linear search\n", target, index);
  } else {
    printf("Element %d not found using linear search\n", target);
  }

  // Search for an element using binary search (recursive)
  target = 17;
  index = binary_search_recursive(arr, 0, n - 1, target);
  if (index != -1) {
    printf("Element %d found at index %d using binary search (recursive)\n", target, index);
  } else {
    printf("Element %d not found using binary search (recursive)\n", target);
  }

  // Search for an element using binary search (iterative)
  target = 11;
  index = binary_search_iterative(arr, n, target);
  if (index != -1) {
    printf("Element %d found at index %d using binary search (iterative)\n", target, index);
  } else {
    printf("Element %d not found using binary search (iterative)\n", target);
  }

  // Search for an element using interpolation search
  target = 9;
  index = interpolation_search(arr, n, target);
  if (index != -1) {
    printf("Element %d found at index %d using interpolation search\n", target, index);
  } else {
    printf("Element %d not found using interpolation search\n", target);
  }

  return 0;
}