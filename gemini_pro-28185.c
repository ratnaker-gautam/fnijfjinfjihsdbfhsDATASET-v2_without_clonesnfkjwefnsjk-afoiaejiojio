//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

// Function to sort the elements of an array using bucket sort
void bucketSort(int* arr, int n) {
  // Create an array of n buckets
  int** buckets = malloc(sizeof(int*) * n);
  for (int i = 0; i < n; i++) {
    buckets[i] = malloc(sizeof(int) * n);
    for (int j = 0; j < n; j++) {
      buckets[i][j] = 0;
    }
  }

  // Distribute the elements of the array into the buckets
  for (int i = 0; i < n; i++) {
    int bucketIndex = arr[i] / n;
    buckets[bucketIndex][buckets[bucketIndex][0]++] = arr[i];
  }

  // Sort the elements of each bucket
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

  // Free the memory allocated for the buckets
  for (int i = 0; i < n; i++) {
    free(buckets[i]);
  }
  free(buckets);
}

// Function to sort the elements of an array using insertion sort
void insertionSort(int* arr, int n) {
  for (int i = 1; i < n; i++) {
    int key = arr[i];
    int j = i - 1;

    while (j >= 0 && key < arr[j]) {
      arr[j + 1] = arr[j];
      j--;
    }

    arr[j + 1] = key;
  }
}

// Function to print the elements of an array
void printArray(int* arr, int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

int main() {
  // Get the size of the array
  int n;
  printf("Enter the size of the array: ");
  scanf("%d", &n);

  // Create an array of n elements
  int* arr = malloc(sizeof(int) * n);

  // Get the elements of the array
  printf("Enter the elements of the array: ");
  for (int i = 0; i < n; i++) {
    scanf("%d", &arr[i]);
  }

  // Sort the array using bucket sort
  bucketSort(arr, n);

  // Print the sorted array
  printf("The sorted array is: ");
  printArray(arr, n);

  // Free the memory allocated for the array
  free(arr);

  return 0;
}