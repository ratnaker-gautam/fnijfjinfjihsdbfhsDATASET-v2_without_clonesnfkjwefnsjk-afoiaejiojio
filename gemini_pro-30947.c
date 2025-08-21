//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>

// Function to sort n elements using bucket sort
void bucketSort(int arr[], int n) {
  // Create n empty buckets
  int buckets[n];
  for (int i = 0; i < n; i++) {
    buckets[i] = 0;
  }

  // Distribute elements into buckets
  for (int i = 0; i < n; i++) {
    // Get the bucket index
    int bucketIndex = arr[i] / n;
    // Increment the count in the bucket
    buckets[bucketIndex]++;
  }

  // Sort each bucket individually
  for (int i = 0; i < n; i++) {
    // Get the bucket index
    int bucketIndex = arr[i] / n;
    // Iterate through the bucket and sort its elements
    for (int j = 0; j < buckets[bucketIndex]; j++) {
      printf("%d ", arr[i]);
    }
  }
}

// Driver code to test the bucket sort function
int main() {
  int arr[] = {3, 1, 4, 2, 5};
  int n = sizeof(arr) / sizeof(arr[0]);
  printf("Original array: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  bucketSort(arr, n);

  printf("Sorted array: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}