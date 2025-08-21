//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: happy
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
  // Create an array of buckets
  int bucketSize = findMax(arr, n) + 1;
  int buckets[bucketSize];

  // Initialize all buckets to empty
  for (int i = 0; i < bucketSize; i++) {
    buckets[i] = 0;
  }

  // Store the elements of the array in their respective buckets
  for (int i = 0; i < n; i++) {
    buckets[arr[i]]++;
  }

  // Sort the elements in each bucket
  for (int i = 0; i < bucketSize; i++) {
    while (buckets[i] > 0) {
      printf("%d ", i);
      buckets[i]--;
    }
  }
}

// Driver code to test the bucket sort
int main() {
  int arr[] = {5, 3, 1, 7, 4, 1, 2, 8, 6};
  int n = sizeof(arr) / sizeof(arr[0]);

  printf("Unsorted array:\n");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }

  bucketSort(arr, n);

  printf("\nSorted array:\n");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }

  return 0;
}