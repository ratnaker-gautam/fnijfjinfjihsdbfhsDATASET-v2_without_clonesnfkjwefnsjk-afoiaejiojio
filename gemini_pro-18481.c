//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

// Function to sort the array using bucket sort
void bucketSort(int *arr, int n) {
  // Create n empty buckets
  int **buckets = malloc(sizeof(int *) * n);
  for (int i = 0; i < n; i++) {
    buckets[i] = malloc(sizeof(int) * n);
  }

  // Initialize the buckets to empty
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      buckets[i][j] = 0;
    }
  }

  // Distribute the elements into the buckets
  for (int i = 0; i < n; i++) {
    int bucketIndex = arr[i] / n;
    buckets[bucketIndex][arr[i] % n] = arr[i];
  }

  // Sort the elements in each bucket
  for (int i = 0; i < n; i++) {
    insertionSort(buckets[i], n);
  }

  // Concatenate the buckets back into the array
  int index = 0;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      arr[index++] = buckets[i][j];
    }
  }

  // Free the memory allocated for the buckets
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

// Driver code to test the bucket sort function
int main() {
  int n;
  printf("Enter the number of elements to be sorted: ");
  scanf("%d", &n);

  int *arr = malloc(sizeof(int) * n);

  printf("Enter the elements to be sorted: ");
  for (int i = 0; i < n; i++) {
    scanf("%d", &arr[i]);
  }

  bucketSort(arr, n);

  printf("Sorted array: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}