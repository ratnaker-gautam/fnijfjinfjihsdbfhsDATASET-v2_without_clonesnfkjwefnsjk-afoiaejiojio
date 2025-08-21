//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: careful
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_SIZE 100000
#define MAX_VALUE 100000

void bucketSort(int arr[], int n) {
  int i, j;
  int max = arr[0];
  for (i = 1; i < n; i++) {
    if (arr[i] > max) {
      max = arr[i];
    }
  }

  int bucketSize = max / n;

  int buckets[n][bucketSize];
  for (i = 0; i < n; i++) {
    for (j = 0; j < bucketSize; j++) {
      buckets[i][j] = 0;
    }
  }

  for (i = 0; i < n; i++) {
    int bucketIndex = arr[i] / bucketSize;
    buckets[bucketIndex][arr[i] % bucketSize]++;
  }

  for (i = 0, j = 0; i < n; i++) {
    for (int k = 0; k < bucketSize; k++) {
      while (buckets[i][k] > 0) {
        arr[j++] = i * bucketSize + k;
        buckets[i][k]--;
      }
    }
  }
}

void printArray(int arr[], int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

int main() {
  int arr[MAX_SIZE];
  srand(time(NULL));
  for (int i = 0; i < MAX_SIZE; i++) {
    arr[i] = rand() % MAX_VALUE;
  }

  printf("Unsorted array:\n");
  printArray(arr, MAX_SIZE);

  bucketSort(arr, MAX_SIZE);

  printf("Sorted array:\n");
  printArray(arr, MAX_SIZE);

  return 0;
}