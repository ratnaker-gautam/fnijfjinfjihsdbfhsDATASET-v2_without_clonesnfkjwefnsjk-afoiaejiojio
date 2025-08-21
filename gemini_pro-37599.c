//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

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

  // Distribute the elements into the buckets
  for (int i = 0; i < n; i++) {
    int bucketIndex = arr[i] / n;
    buckets[bucketIndex][buckets[bucketIndex][0]++] = arr[i];
  }

  // Sort each bucket
  for (int i = 0; i < n; i++) {
    insertionSort(buckets[i], buckets[i][0]);
  }

  // Concatenate the buckets into a single sorted array
  int index = 0;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < buckets[i][0]; j++) {
      arr[index++] = buckets[i][j];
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

// Function to print an array
void printArray(int *arr, int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

// Driver code to test the bucket sort
int main() {
  int arr[] = {5, 3, 1, 7, 4, 1, 2, 8, 6};
  int n = sizeof(arr) / sizeof(arr[0]);

  bucketSort(arr, n);

  printf("Sorted array: ");
  printArray(arr, n);

  return 0;
}