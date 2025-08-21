//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

void bucketSort(int *arr, int n) {
  int i, j;
  int max = arr[0];
  int min = arr[0];

  // Determine the maximum and minimum values in the array
  for (i = 1; i < n; i++) {
    if (arr[i] > max) {
      max = arr[i];
    }
    if (arr[i] < min) {
      min = arr[i];
    }
  }

  // Create an array of buckets
  int numBuckets = max - min + 1;
  int **buckets = (int **)malloc(sizeof(int *) * numBuckets);
  for (i = 0; i < numBuckets; i++) {
    buckets[i] = (int *)malloc(sizeof(int) * n);
  }

  // Distribute the elements into the buckets
  for (i = 0; i < n; i++) {
    int bucketIndex = arr[i] - min;
    buckets[bucketIndex][0]++;
    buckets[bucketIndex][buckets[bucketIndex][0]] = arr[i];
  }

  // Sort the elements in each bucket
  for (i = 0; i < numBuckets; i++) {
    int bucketSize = buckets[i][0];
    insertionSort(buckets[i], bucketSize);
  }

  // Concatenate the sorted buckets into the original array
  int index = 0;
  for (i = 0; i < numBuckets; i++) {
    int bucketSize = buckets[i][0];
    for (j = 1; j <= bucketSize; j++) {
      arr[index] = buckets[i][j];
      index++;
    }
  }

  // Free the memory allocated for the buckets
  for (i = 0; i < numBuckets; i++) {
    free(buckets[i]);
  }
  free(buckets);
}

void insertionSort(int *arr, int n) {
  int i, j;
  int key;
  for (i = 1; i < n; i++) {
    key = arr[i];
    j = i - 1;
    while (j >= 0 && key < arr[j]) {
      arr[j + 1] = arr[j];
      j--;
    }
    arr[j + 1] = key;
  }
}

int main() {
  int arr[] = {5, 3, 1, 2, 4};
  int n = sizeof(arr) / sizeof(arr[0]);

  bucketSort(arr, n);

  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }

  printf("\n");

  return 0;
}