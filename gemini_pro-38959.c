//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000
#define BUCKET_SIZE 10

// Function to sort a list of numbers using bucket sort
void bucketSort(int list[], int size) {
  // Create a bucket for each digit
  int buckets[BUCKET_SIZE][MAX_SIZE];

  // Initialize all buckets to be empty
  for (int i = 0; i < BUCKET_SIZE; i++) {
    for (int j = 0; j < MAX_SIZE; j++) {
      buckets[i][j] = 0;
    }
  }

  // Distribute the numbers into the appropriate buckets
  for (int i = 0; i < size; i++) {
    int bucketIndex = list[i] / BUCKET_SIZE;
    int indexInBucket = list[i] % BUCKET_SIZE;
    buckets[bucketIndex][indexInBucket] = list[i];
  }

  // Sort each bucket
  for (int i = 0; i < BUCKET_SIZE; i++) {
    insertionSort(buckets[i], MAX_SIZE);
  }

  // Gather the numbers back into the list
  int index = 0;
  for (int i = 0; i < BUCKET_SIZE; i++) {
    for (int j = 0; j < MAX_SIZE; j++) {
      if (buckets[i][j] != 0) {
        list[index++] = buckets[i][j];
      }
    }
  }
}

// Function to sort a list of numbers using insertion sort
void insertionSort(int list[], int size) {
  for (int i = 1; i < size; i++) {
    int key = list[i];
    int j = i - 1;

    while (j >= 0 && list[j] > key) {
      list[j + 1] = list[j];
      j--;
    }

    list[j + 1] = key;
  }
}

// Function to print a list of numbers
void printList(int list[], int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", list[i]);
  }

  printf("\n");
}

int main() {
  // Initialize the list of numbers
  int list[] = {45, 22, 78, 35, 12, 90, 88, 60, 55, 10};
  int size = sizeof(list) / sizeof(list[0]);

  // Sort the list using bucket sort
  bucketSort(list, size);

  // Print the sorted list
  printf("Sorted list: ");
  printList(list, size);

  return 0;
}