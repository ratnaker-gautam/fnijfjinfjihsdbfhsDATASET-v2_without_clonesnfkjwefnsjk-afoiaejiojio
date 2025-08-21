//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

// Function to insert an element into a bucket
void insertIntoBucket(int *bucket, int size, int element) {
  for (int i = 0; i < size; i++) {
    if (bucket[i] == -1) {
      bucket[i] = element;
      return;
    }
  }
}

// Function to sort an array using bucket sort
void bucketSort(int *arr, int size) {
  // Create an array of buckets
  int **buckets = (int **)malloc(sizeof(int *) * size);
  for (int i = 0; i < size; i++) {
    buckets[i] = (int *)malloc(sizeof(int) * size);
    for (int j = 0; j < size; j++) {
      buckets[i][j] = -1;
    }
  }

  // Insert each element into a bucket
  for (int i = 0; i < size; i++) {
    int bucketIndex = arr[i] / size;
    insertIntoBucket(buckets[bucketIndex], size, arr[i]);
  }

  // Sort each bucket
  for (int i = 0; i < size; i++) {
    insertionSort(buckets[i], size);
  }

  // Concatenate the sorted buckets into the original array
  int index = 0;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      if (buckets[i][j] != -1) {
        arr[index++] = buckets[i][j];
      }
    }
  }

  // Free the memory allocated for the buckets
  for (int i = 0; i < size; i++) {
    free(buckets[i]);
  }
  free(buckets);
}

// Function to sort an array using insertion sort
void insertionSort(int *arr, int size) {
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

// Function to print an array
void printArray(int *arr, int size) {
  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

int main() {
  // Get the size of the array
  int size;
  printf("Enter the size of the array: ");
  scanf("%d", &size);

  // Get the elements of the array
  int *arr = (int *)malloc(sizeof(int) * size);
  printf("Enter the elements of the array: ");
  for (int i = 0; i < size; i++) {
    scanf("%d", &arr[i]);
  }

  // Sort the array using bucket sort
  bucketSort(arr, size);

  // Print the sorted array
  printf("The sorted array is: ");
  printArray(arr, size);

  // Free the memory allocated for the array
  free(arr);

  return 0;
}