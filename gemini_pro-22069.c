//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: medieval
// A faire example of bucket sort in a medieval style

#include <stdio.h>
#include <stdlib.h>

// Array of buckets
int *buckets[10];

// Function to sort an array using bucket sort
void bucketSort(int arr[], int n) {
  // Create buckets
  for (int i = 0; i < 10; i++) {
    buckets[i] = (int *)malloc(sizeof(int) * n);
  }

  // Initialize buckets
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < n; j++) {
      buckets[i][j] = 0;
    }
  }

  // Distribute elements into buckets
  for (int i = 0; i < n; i++) {
    int bucketIndex = arr[i] / 10;
    buckets[bucketIndex][i] = arr[i];
  }

  // Sort each bucket
  for (int i = 0; i < 10; i++) {
    insertionSort(buckets[i], n);
  }

  // Concatenate buckets
  int index = 0;
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < n; j++) {
      arr[index++] = buckets[i][j];
    }
  }

  // Free buckets
  for (int i = 0; i < 10; i++) {
    free(buckets[i]);
  }
}

// Function to sort an array using insertion sort
void insertionSort(int arr[], int n) {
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

// Main function
int main() {
  // Get the array from the user
  int n;
  printf("Enter the number of elements: ");
  scanf("%d", &n);

  int arr[n];
  printf("Enter the elements: ");
  for (int i = 0; i < n; i++) {
    scanf("%d", &arr[i]);
  }

  // Sort the array using bucket sort
  bucketSort(arr, n);

  // Print the sorted array
  printf("Sorted array: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }

  return 0;
}