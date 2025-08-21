//Code Llama-13B DATASET v1.0 Category: Sorting ; Style: calm
// Sorting Example Program

#include <stdio.h>

// Function to sort an array
void sort(int arr[], int n) {
  // Initialize a temporary variable
  int temp;

  // Loop through the array
  for (int i = 0; i < n; i++) {
    // Initialize a variable to track the minimum index
    int min_index = i;

    // Loop through the remaining elements
    for (int j = i + 1; j < n; j++) {
      // If the current element is smaller than the minimum element, update the minimum index
      if (arr[j] < arr[min_index]) {
        min_index = j;
      }
    }

    // Swap the current element with the minimum element
    temp = arr[i];
    arr[i] = arr[min_index];
    arr[min_index] = temp;
  }
}

// Function to print the array
void print_array(int arr[], int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

// Main function
int main() {
  // Initialize an array with unsorted elements
  int arr[] = {3, 5, 2, 1, 4};
  int n = sizeof(arr) / sizeof(arr[0]);

  // Sort the array
  sort(arr, n);

  // Print the sorted array
  print_array(arr, n);

  return 0;
}