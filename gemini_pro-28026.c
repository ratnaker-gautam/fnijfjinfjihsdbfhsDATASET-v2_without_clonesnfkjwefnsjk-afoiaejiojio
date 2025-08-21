//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_SIZE 5
#define MAX_VALUE 100
#define MIN_VALUE 0

// Function to sort the input array using bucket sort
void bucketSort(int *input, int size) {
  // Create an array of buckets
  int buckets[BUCKET_SIZE][MAX_VALUE - MIN_VALUE + 1];

  // Initialize all buckets to empty
  for (int i = 0; i < BUCKET_SIZE; i++) {
    for (int j = 0; j <= MAX_VALUE - MIN_VALUE; j++) {
      buckets[i][j] = 0;
    }
  }

  // Distribute the input array elements into buckets
  for (int i = 0; i < size; i++) {
    int bucketIndex = (input[i] - MIN_VALUE) / BUCKET_SIZE;
    int valueIndex = input[i] - MIN_VALUE - bucketIndex * BUCKET_SIZE;
    buckets[bucketIndex][valueIndex]++;
  }

  // Sort each bucket using insertion sort
  for (int i = 0; i < BUCKET_SIZE; i++) {
    int startIndex = i * BUCKET_SIZE;
    int endIndex = startIndex + BUCKET_SIZE - 1;
    for (int j = startIndex + 1; j <= endIndex; j++) {
      int key = input[j];
      int k = j - 1;

      while (k >= startIndex && input[k] > key) {
        input[k + 1] = input[k];
        k--;
      }

      input[k + 1] = key;
    }
  }

  // Concatenate all buckets into the input array
  int index = 0;
  for (int i = 0; i < BUCKET_SIZE; i++) {
    for (int j = 0; j <= MAX_VALUE - MIN_VALUE; j++) {
      for (int k = 0; k < buckets[i][j]; k++) {
        input[index++] = MIN_VALUE + i * BUCKET_SIZE + j;
      }
    }
  }
}

// Function to print the input array
void printArray(int *input, int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", input[i]);
  }

  printf("\n");
}

int main() {
  // Initialize the input array
  int input[] = {45, 23, 12, 78, 34, 67, 19, 56, 89, 10};
  int size = sizeof(input) / sizeof(input[0]);

  // Sort the input array using bucket sort
  bucketSort(input, size);

  // Print the sorted input array
  printf("The sorted array is: ");
  printArray(input, size);

  return 0;
}