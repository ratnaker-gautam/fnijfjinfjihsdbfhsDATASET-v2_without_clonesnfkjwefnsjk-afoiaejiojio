//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: detailed
#include <stdlib.h>
#include <stdio.h>

#define MAX_SIZE 100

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
  int buckets[MAX_SIZE];

  // Initialize all buckets to empty
  for (int i = 0; i < MAX_SIZE; i++) {
    buckets[i] = 0;
  }

  // Distribute elements into buckets
  for (int i = 0; i < n; i++) {
    buckets[arr[i]]++;
  }

  // Sort elements in each bucket
  for (int i = 0, j = 0; i < MAX_SIZE; i++) {
    while (buckets[i] > 0) {
      arr[j++] = i;
      buckets[i]--;
    }
  }
}

// Function to print an array
void printArray(int arr[], int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

// Driver code
int main() {
  int arr[] = {10, 5, 7, 2, 9, 4, 8, 1};
  int n = sizeof(arr) / sizeof(arr[0]);

  // Find the maximum element in the array
  int max = findMax(arr, n);

  // Create an array of buckets
  int buckets[max + 1];

  // Initialize all buckets to empty
  for (int i = 0; i <= max; i++) {
    buckets[i] = 0;
  }

  // Distribute elements into buckets
  for (int i = 0; i < n; i++) {
    buckets[arr[i]]++;
  }

  // Sort elements in each bucket
  for (int i = 0, j = 0; i <= max; i++) {
    while (buckets[i] > 0) {
      arr[j++] = i;
      buckets[i]--;
    }
  }

  // Print the sorted array
  printArray(arr, n);

  return 0;
}