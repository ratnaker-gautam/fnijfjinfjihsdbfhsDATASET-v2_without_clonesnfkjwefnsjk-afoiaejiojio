//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: curious
#include <stdio.h>
#include <stdlib.h>

// Declare the bucket size.
#define BUCKET_SIZE 5

// Function to sort an array using bucket sort.
void bucketSort(int *arr, int n) {
  // Create n empty buckets.
  int buckets[n][BUCKET_SIZE];

  // Initialize all buckets to be empty.
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < BUCKET_SIZE; j++) {
      buckets[i][j] = 0;
    }
  }

  // Distribute the elements of the array into the buckets.
  for (int i = 0; i < n; i++) {
    int bucketIndex = arr[i] / BUCKET_SIZE;
    buckets[bucketIndex][arr[i] % BUCKET_SIZE] = arr[i];
  }

  // Sort each bucket individually.
  for (int i = 0; i < n; i++) {
    quickSort(buckets[i], BUCKET_SIZE);
  }

  // Concatenate the sorted buckets back into the array.
  int index = 0;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < BUCKET_SIZE; j++) {
      if (buckets[i][j] != 0) {
        arr[index++] = buckets[i][j];
      }
    }
  }
}

// Function to sort an array using quick sort.
void quickSort(int *arr, int n) {
  if (n <= 1) {
    return;
  }

  int pivot = arr[n / 2];
  int left[n / 2];
  int right[n / 2];
  int leftIndex = 0;
  int rightIndex = 0;

  for (int i = 0; i < n; i++) {
    if (arr[i] < pivot) {
      left[leftIndex++] = arr[i];
    } else if (arr[i] > pivot) {
      right[rightIndex++] = arr[i];
    }
  }

  quickSort(left, leftIndex);
  quickSort(right, rightIndex);

  for (int i = 0; i < leftIndex; i++) {
    arr[i] = left[i];
  }

  arr[leftIndex] = pivot;

  for (int i = 0; i < rightIndex; i++) {
    arr[leftIndex + 1 + i] = right[i];
  }
}

// Function to print an array.
void printArray(int *arr, int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }

  printf("\n");
}

// Driver code.
int main() {
  int arr[] = {4, 2, 1, 5, 3};
  int n = sizeof(arr) / sizeof(arr[0]);

  bucketSort(arr, n);

  printArray(arr, n);

  return 0;
}