//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

// Function to sort an array using bucket sort
void bucketSort(int *arr, int n) {
  // Create n empty buckets
  int **buckets = (int **)malloc(sizeof(int *) * n);
  for (int i = 0; i < n; i++) {
    buckets[i] = (int *)malloc(sizeof(int));
    buckets[i][0] = 0;
  }

  // Distribute elements into buckets
  for (int i = 0; i < n; i++) {
    int bucketIndex = arr[i] / n;
    buckets[bucketIndex][buckets[bucketIndex][0]++] = arr[i];
  }

  // Sort each bucket
  for (int i = 0; i < n; i++) {
    insertionSort(buckets[i], buckets[i][0]);
  }

  // Concatenate buckets into a single sorted array
  int index = 0;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < buckets[i][0]; j++) {
      arr[index++] = buckets[i][j];
    }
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

// Main function
int main() {
  int arr[] = {5, 3, 1, 7, 4, 1, 2, 8, 6};
  int n = sizeof(arr) / sizeof(arr[0]);
  printf("Unsorted array: ");
  printArray(arr, n);

  bucketSort(arr, n);

  printf("Sorted array: ");
  printArray(arr, n);

  return 0;
}