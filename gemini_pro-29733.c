//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: brave
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_SIZE 5
#define MAX_NUM 100

// Function to sort an array using bucket sort
void bucketSort(int *arr, int n) {
  // Create n empty buckets
  int buckets[n][BUCKET_SIZE];

  // Initialize all buckets to be empty
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < BUCKET_SIZE; j++) {
      buckets[i][j] = 0;
    }
  }

  // Distribute the elements of the array into the buckets
  for (int i = 0; i < n; i++) {
    int bucketIndex = arr[i] / BUCKET_SIZE;
    int bucketSlot = arr[i] % BUCKET_SIZE;
    buckets[bucketIndex][bucketSlot]++;
  }

  // Sort the elements in each bucket
  for (int i = 0; i < n; i++) {
    int bucketIndex = arr[i] / BUCKET_SIZE;
    int bucketSlot = arr[i] % BUCKET_SIZE;
    int count = 0;
    for (int j = 0; j < BUCKET_SIZE; j++) {
      if (buckets[bucketIndex][j] > 0) {
        buckets[bucketIndex][j]--;
        arr[count++] = bucketIndex * BUCKET_SIZE + j;
      }
    }
  }
}

// Function to print an array
void printArray(int *arr, int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

// Driver code to test the bucket sort function
int main() {
  int arr[] = {38, 27, 43, 3, 9, 82, 10};
  int n = sizeof(arr) / sizeof(arr[0]);

  printf("Unsorted array:\n");
  printArray(arr, n);

  bucketSort(arr, n);

  printf("Sorted array:\n");
  printArray(arr, n);

  return 0;
}