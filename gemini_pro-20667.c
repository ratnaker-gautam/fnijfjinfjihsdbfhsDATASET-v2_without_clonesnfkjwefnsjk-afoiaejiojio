//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>

// Function to get the maximum value in an array
int getMax(int arr[], int n) {
  int max = arr[0];
  for (int i = 1; i < n; i++) {
    if (arr[i] > max) {
      max = arr[i];
    }
  }
  return max;
}

// Function to perform bucket sort
void bucketSort(int arr[], int n) {
  // Get the maximum value in the array
  int max = getMax(arr, n);

  // Create an array of buckets
  int buckets[max + 1];

  // Initialize all buckets to empty
  for (int i = 0; i <= max; i++) {
    buckets[i] = 0;
  }

  // Distribute the elements into the buckets
  for (int i = 0; i < n; i++) {
    buckets[arr[i]]++;
  }

  // Sort the elements in each bucket
  for (int i = 0; i <= max; i++) {
    while (buckets[i] > 0) {
      printf("%d ", i);
      buckets[i]--;
    }
  }
}

int main() {
  // Array of integers to be sorted
  int arr[] = {3, 1, 4, 2, 5};
  int n = sizeof(arr) / sizeof(arr[0]);
  printf("Unsorted array: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }

  printf("\n\n");

  // Perform bucket sort
  bucketSort(arr, n);

  printf("Sorted array: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }

  printf("\n\n");
  return 0;
}