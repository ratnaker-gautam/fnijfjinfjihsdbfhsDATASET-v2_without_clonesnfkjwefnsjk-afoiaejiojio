//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Macros for performance-critical components
#define LIKELY(x) __builtin_expect(!!(x), 1)
#define UNLIKELY(x) __builtin_expect(!!(x), 0)

// Function to calculate the sum of an array
int sum_array(int *arr, int len) {
  int sum = 0;
  for (int i = 0; LIKELY(i < len); i++) {
    sum += arr[i];
  }
  return sum;
}

// Function to find the maximum element in an array
int max_element(int *arr, int len) {
  int max = arr[0];
  for (int i = 1; UNLIKELY(i < len); i++) {
    if (arr[i] > max) {
      max = arr[i];
    }
  }
  return max;
}

// Function to sort an array using bubble sort
void bubble_sort(int *arr, int len) {
  int swapped = 1;
  while (LIKELY(swapped)) {
    swapped = 0;
    for (int i = 1; UNLIKELY(i < len); i++) {
      if (arr[i - 1] > arr[i]) {
        int temp = arr[i - 1];
        arr[i - 1] = arr[i];
        arr[i] = temp;
        swapped = 1;
      }
    }
  }
}

int main() {
  // Initialize an array
  int arr[] = {1, 3, 5, 2, 4};
  int len = sizeof(arr) / sizeof(arr[0]);

  // Calculate the sum of the array
  int sum = sum_array(arr, len);

  // Find the maximum element in the array
  int max = max_element(arr, len);

  // Sort the array using bubble sort
  bubble_sort(arr, len);

  // Print the results
  printf("Sum: %d\n", sum);
  printf("Max: %d\n", max);
  printf("Sorted array: ");
  for (int i = 0; i < len; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}