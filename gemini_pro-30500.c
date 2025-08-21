//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: excited
#include <stdio.h>
#include <stdlib.h>

// Get the maximum element in an array
int getMax(int arr[], int n) {
  int max = arr[0];
  for (int i = 1; i < n; i++) {
    if (arr[i] > max) {
      max = arr[i];
    }
  }
  return max;
}

// Perform bucket sort on an array
void bucketSort(int arr[], int n) {
  // Get the maximum element in the array
  int max = getMax(arr, n);

  // Create an array of buckets
  int buckets[max + 1];

  // Initialize all buckets to empty
  for (int i = 0; i <= max; i++) {
    buckets[i] = 0;
  }

  // Put elements into buckets
  for (int i = 0; i < n; i++) {
    buckets[arr[i]]++;
  }

  // Sort elements in each bucket
  for (int i = 0; i <= max; i++) {
    while (buckets[i] > 0) {
      printf("%d ", i);
      buckets[i]--;
    }
  }
}

// Print an array
void printArray(int arr[], int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

int main() {
  // Create an array of integers
  int arr[] = {1, 4, 2, 7, 5, 6, 3, 8};
  int n = sizeof(arr) / sizeof(arr[0]);

  // Perform bucket sort on the array
  bucketSort(arr, n);

  // Print the sorted array
  printArray(arr, n);

  return 0;
}