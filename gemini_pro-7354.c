//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

// Function to sort an array using bucket sort
void bucketSort(int *arr, int n) {
  // Create n empty buckets
  int **buckets = malloc(n * sizeof(int *));
  for (int i = 0; i < n; i++) {
    buckets[i] = malloc(n * sizeof(int));
  }

  // Initialize all buckets to be empty
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      buckets[i][j] = 0;
    }
  }

  // Insert elements into their respective buckets
  for (int i = 0; i < n; i++) {
    int bucketIndex = arr[i] / n;
    buckets[bucketIndex][arr[i] % n] = arr[i];
  }

  // Sort each bucket using insertion sort
  for (int i = 0; i < n; i++) {
    insertionSort(buckets[i], n);
  }

  // Concatenate all buckets into arr
  int index = 0;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      arr[index++] = buckets[i][j];
    }
  }

  // Free the memory allocated for buckets
  for (int i = 0; i < n; i++) {
    free(buckets[i]);
  }
  free(buckets);
}

// Function to sort an array using insertion sort
void insertionSort(int *arr, int n) {
  for (int i = 1; i < n; i++) {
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
void printArray(int *arr, int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

// Main function
int main() {
  // Get the size of the array
  int n;
  printf("Enter the size of the array: ");
  scanf("%d", &n);

  // Get the elements of the array
  int *arr = malloc(n * sizeof(int));
  printf("Enter the elements of the array: ");
  for (int i = 0; i < n; i++) {
    scanf("%d", &arr[i]);
  }

  // Sort the array using bucket sort
  bucketSort(arr, n);

  // Print the sorted array
  printf("Sorted array: ");
  printArray(arr, n);

  // Free the memory allocated for the array
  free(arr);

  return 0;
}