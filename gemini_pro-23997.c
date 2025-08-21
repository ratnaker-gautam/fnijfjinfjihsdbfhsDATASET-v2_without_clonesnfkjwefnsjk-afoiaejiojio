//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: modular
#include <stdio.h>
#include <stdlib.h>

// Function to find the maximum element in an array
int findMax(int arr[], int n) {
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
  // Find the maximum element in the array
  int max = findMax(arr, n);

  // Create an array of buckets
  int buckets[max + 1];

  // Initialize all buckets to empty
  for (int i = 0; i <= max; i++) {
    buckets[i] = 0;
  }

  // Insert elements into buckets
  for (int i = 0; i < n; i++) {
    buckets[arr[i]]++;
  }

  // Sort elements in buckets
  for (int i = 0; i <= max; i++) {
    while (buckets[i] > 0) {
      printf("%d ", i);
      buckets[i]--;
    }
  }
}

// Driver code
int main() {
  int arr[] = {3, 2, 1, 4, 5};
  int n = sizeof(arr) / sizeof(arr[0]);

  bucketSort(arr, n);

  return 0;
}