//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000
#define BUCKET_SIZE 10

// Function to create an array of buckets.
int** createBuckets(int size) {
  int** buckets = (int**)malloc(sizeof(int*) * size);
  for (int i = 0; i < size; i++) {
    buckets[i] = (int*)malloc(sizeof(int) * BUCKET_SIZE);
  }
  return buckets;
}

// Function to free the memory allocated for the buckets.
void freeBuckets(int** buckets, int size) {
  for (int i = 0; i < size; i++) {
    free(buckets[i]);
  }
  free(buckets);
}

// Function to sort the array using bucket sort.
void bucketSort(int* arr, int size) {
  // Create an array of buckets.
  int** buckets = createBuckets(BUCKET_SIZE);

  // Insert the elements into the buckets.
  for (int i = 0; i < size; i++) {
    int bucketIndex = arr[i] / BUCKET_SIZE;
    buckets[bucketIndex][0]++;
    buckets[bucketIndex][buckets[bucketIndex][0]] = arr[i];
  }

  // Sort each bucket individually.
  for (int i = 0; i < BUCKET_SIZE; i++) {
    insertionSort(buckets[i], buckets[i][0]);
  }

  // Concatenate the sorted buckets into a single array.
  int index = 0;
  for (int i = 0; i < BUCKET_SIZE; i++) {
    for (int j = 1; j <= buckets[i][0]; j++) {
      arr[index++] = buckets[i][j];
    }
  }

  // Free the memory allocated for the buckets.
  freeBuckets(buckets, BUCKET_SIZE);
}

// Function to sort an array using insertion sort.
void insertionSort(int* arr, int size) {
  for (int i = 1; i < size; i++) {
    int key = arr[i];
    int j = i - 1;
    while (j >= 0 && arr[j] > key) {
      arr[j + 1] = arr[j];
      j--;
    }
    arr[j + 1] = key;
  }
}

// Function to print the array.
void printArray(int* arr, int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

int main() {
  // Create an array of unsorted numbers.
  int arr[] = {34, 25, 12, 98, 76, 45, 19, 63, 52, 87, 11, 49};
  int size = sizeof(arr) / sizeof(arr[0]);

  // Sort the array using bucket sort.
  bucketSort(arr, size);

  // Print the sorted array.
  printf("Sorted array: ");
  printArray(arr, size);

  return 0;
}