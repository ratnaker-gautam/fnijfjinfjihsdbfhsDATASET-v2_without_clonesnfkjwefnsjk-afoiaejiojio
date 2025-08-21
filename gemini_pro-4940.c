//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Function to sort the array using bucket sort
void bucketSort(int *arr, int size) {
  // Create buckets
  int buckets[MAX_SIZE][MAX_SIZE];
  for (int i = 0; i < MAX_SIZE; i++) {
    for (int j = 0; j < MAX_SIZE; j++) {
      buckets[i][j] = 0;
    }
  }

  // Distribute elements into buckets
  for (int i = 0; i < size; i++) {
    int bucketIndex = arr[i] / MAX_SIZE;
    int elementIndex = arr[i] % MAX_SIZE;
    buckets[bucketIndex][elementIndex]++;
  }

  // Sort elements in each bucket
  for (int i = 0; i < MAX_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < MAX_SIZE; j++) {
      while (buckets[i][j] > 0) {
        arr[count] = i * MAX_SIZE + j;
        count++;
        buckets[i][j]--;
      }
    }
  }
}

// Function to print the array
void printArray(int *arr, int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

// Driver code
int main() {
  int arr[] = {38, 27, 43, 3, 9, 82, 10};
  int size = sizeof(arr) / sizeof(arr[0]);

  printf("Unsorted array: ");
  printArray(arr, size);

  bucketSort(arr, size);

  printf("Sorted array: ");
  printArray(arr, size);

  return 0;
}