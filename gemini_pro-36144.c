//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

typedef struct Bucket {
  int *arr;
  int size;
} Bucket;

void bucketSort(int *arr, int size) {
  int i, j, k;
  int max = arr[0];
  int min = arr[0];

  for (i = 1; i < size; i++) {
    if (arr[i] > max)
      max = arr[i];
    if (arr[i] < min)
      min = arr[i];
  }

  int bucketSize = (max - min) / size;
  Bucket *buckets = (Bucket *)malloc(sizeof(Bucket) * size);

  for (i = 0; i < size; i++) {
    buckets[i].arr = (int *)malloc(sizeof(int) * size);
    buckets[i].size = 0;
  }

  for (i = 0; i < size; i++) {
    int index = (arr[i] - min) / bucketSize;
    buckets[index].arr[buckets[index].size++] = arr[i];
  }

  for (i = 0; i < size; i++) {
    insertionSort(buckets[i].arr, buckets[i].size);
  }

  int index = 0;
  for (i = 0; i < size; i++) {
    for (j = 0; j < buckets[i].size; j++) {
      arr[index++] = buckets[i].arr[j];
    }
    free(buckets[i].arr);
  }
  free(buckets);
}

void insertionSort(int *arr, int size) {
  int i, j, key;
  for (i = 1; i < size; i++) {
    key = arr[i];
    j = i - 1;
    while (j >= 0 && arr[j] > key) {
      arr[j + 1] = arr[j];
      j--;
    }
    arr[j + 1] = key;
  }
}

int main() {
  int arr[] = {64, 34, 25, 12, 22, 11, 90};
  int size = sizeof(arr) / sizeof(arr[0]);

  printf("Unsorted array: ");
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  bucketSort(arr, size);

  printf("Sorted array: ");
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}