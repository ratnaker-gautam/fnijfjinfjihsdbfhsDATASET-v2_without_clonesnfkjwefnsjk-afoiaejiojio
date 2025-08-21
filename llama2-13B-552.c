//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Function to sort an array of integers
void sortArray(int arr[], int low, int high) {
  int i, j, temp;

  if (low < high) {
    // Divide the array into two parts
    int mid = (low + high) / 2;

    // Recursively sort the left and right parts
    sortArray(arr, low, mid);
    sortArray(arr, mid + 1, high);

    // Merge the two sorted parts into a single sorted array
    for (i = low; i <= high; i++) {
      // Find the smallest element in the left part
      for (j = low; j < mid; j++) {
        if (arr[j] <= arr[i]) {
          temp = arr[j];
          arr[j] = arr[i];
          arr[i] = temp;
        }
      }

      // Find the smallest element in the right part
      for (; j < high; j++) {
        if (arr[j] <= arr[i]) {
          temp = arr[j];
          arr[j] = arr[i];
          arr[i] = temp;
        }
      }
    }
  }
}

int main() {
  int arr[MAX_LENGTH] = {3, 1, 2, 6, 4};
  int n = sizeof(arr) / sizeof(arr[0]);

  // Sort the array in ascending order
  sortArray(arr, 0, n - 1);

  // Print the sorted array
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }

  return 0;
}