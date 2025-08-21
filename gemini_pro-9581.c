//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to sort the input array using bucket sort
void bucketSort(int *arr, int n) {
  // Create an array of n buckets
  int **buckets = malloc(sizeof(int *) * n);
  for (int i = 0; i < n; i++) {
    buckets[i] = malloc(sizeof(int) * n);
  }

  // Initialize all buckets to empty
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      buckets[i][j] = 0;
    }
  }

  // Distribute the elements into the buckets
  for (int i = 0; i < n; i++) {
    int bucketIndex = arr[i] / n;
    buckets[bucketIndex][arr[i] % n]++;
  }

  // Sort each bucket using insertion sort
  for (int i = 0; i < n; i++) {
    insertionSort(buckets[i], n);
  }

  // Concatenate the sorted buckets back into the input array
  int index = 0;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      if (buckets[i][j] > 0) {
        arr[index++] = i * n + j;
      }
    }
  }

  // Free the memory allocated for the buckets
  for (int i = 0; i < n; i++) {
    free(buckets[i]);
  }
  free(buckets);
}

// Function to sort an array using insertion sort
void insertionSort(int *arr, int n) {
  for (int i = 1; i < n; i++) {
    int key = arr[i];
    int j = i - 1;

    while (j >= 0 && arr[j] > key) {
      arr[j + 1] = arr[j];
      j--;
    }
    arr[j + 1] = key;
  }
}

// Function to print the array
void printArray(int *arr, int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

int main() {
  // Input array
  int arr[] = {4, 5, 6, 7, 1, 2, 3, 8, 9, 10};
  int n = sizeof(arr) / sizeof(arr[0]);

  // Sort the array using bucket sort
  bucketSort(arr, n);

  // Print the sorted array
  printArray(arr, n);

  return 0;
}