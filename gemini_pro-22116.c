//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

// Declare the bucket sort function
void bucketSort(int *arr, int n) {
  // Create n empty buckets
  int **buckets = malloc(n * sizeof(int *));
  for (int i = 0; i < n; i++) {
    buckets[i] = malloc(n * sizeof(int));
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

  // Sort the elements in each bucket
  for (int i = 0; i < n; i++) {
    insertionSort(buckets[i], buckets[i][0]);
  }

  // Concatenate the sorted buckets into the original array
  int index = 0;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < buckets[i][0]; j++) {
      arr[index++] = buckets[i][j];
    }
  }

  // Free the allocated memory
  for (int i = 0; i < n; i++) {
    free(buckets[i]);
  }
  free(buckets);
}

// Declare the insertion sort function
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

// Main function to test the bucket sort
int main() {
  // Generate a random array of integers
  int n = 100;
  int *arr = malloc(n * sizeof(int));
  for (int i = 0; i < n; i++) {
    arr[i] = rand() % 100;
  }

  // Print the original array
  printf("Original array:\n");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  // Sort the array using bucket sort
  bucketSort(arr, n);

  // Print the sorted array
  printf("Sorted array:\n");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  // Free the allocated memory
  free(arr);

  return 0;
}