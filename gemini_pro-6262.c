//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to sort an array using bucket sort
void bucketSort(int *arr, int n) {
  // Create n empty buckets
  int **buckets = (int **)malloc(n * sizeof(int *));
  for (int i = 0; i < n; i++) {
    buckets[i] = (int *)malloc(n * sizeof(int));
  }

  // Initialize all buckets to be empty
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      buckets[i][j] = 0;
    }
  }

  // Distribute elements into buckets
  for (int i = 0; i < n; i++) {
    int bucketIndex = arr[i] / n;
    buckets[bucketIndex][buckets[bucketIndex][0]++] = arr[i];
  }

  // Sort each bucket
  for (int i = 0; i < n; i++) {
    int size = buckets[i][0];
    insertionSort(buckets[i], size);
  }

  // Concatenate all buckets into arr[]
  int index = 0;
  for (int i = 0; i < n; i++) {
    int size = buckets[i][0];
    for (int j = 1; j <= size; j++) {
      arr[index++] = buckets[i][j];
    }
  }

  // Free memory allocated for buckets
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
      j = j - 1;
    }
    arr[j + 1] = key;
  }
}

// Function to print an array
void printArray(int *arr, int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

// Driver code to test the bucket sort
int main() {
  int arr[] = {38, 27, 43, 3, 9, 82, 10};
  int n = sizeof(arr) / sizeof(arr[0]);

  bucketSort(arr, n);

  printf("Sorted array: ");
  printArray(arr, n);

  return 0;
}