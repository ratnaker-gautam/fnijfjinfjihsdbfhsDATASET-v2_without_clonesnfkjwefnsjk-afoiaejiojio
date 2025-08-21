//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>

// Function to swap two elements
void swap(int *a, int *b) {
  int temp = *a;
  *a = *b;
  *b = temp;
}

// Function to find the maximum element in an array
int findMax(int arr[], int n) {
  int max = arr[0];
  for (int i = 1; i < n; i++) {
    if (arr[i] > max) {
      max = arr[i];
    }
  }
  return max;
}

// Function to perform bucket sort
void bucketSort(int arr[], int n) {
  // Create an array of buckets
  int **buckets = malloc(sizeof(int *) * n);
  for (int i = 0; i < n; i++) {
    buckets[i] = malloc(sizeof(int) * n);
  }

  // Initialize all buckets to be empty
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      buckets[i][j] = 0;
    }
  }

  // Distribute elements into buckets
  int max = findMax(arr, n);
  for (int i = 0; i < n; i++) {
    int bucketIndex = arr[i] * n / max;
    buckets[bucketIndex][arr[i]]++;
  }

  // Sort elements in each bucket
  for (int i = 0; i < n; i++) {
    int count = 0;
    for (int j = 0; j < n; j++) {
      while (buckets[i][j] > 0) {
        arr[count++] = j;
        buckets[i][j]--;
      }
    }
  }

  // Free the memory allocated for buckets
  for (int i = 0; i < n; i++) {
    free(buckets[i]);
  }
  free(buckets);
}

// Function to print an array
void printArray(int arr[], int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

// Driver code to test the bucket sort function
int main() {
  int arr[] = {3, 1, 4, 2, 5, 6, 7, 8, 9, 10};
  int n = sizeof(arr) / sizeof(arr[0]);

  printf("Unsorted array: ");
  printArray(arr, n);

  bucketSort(arr, n);

  printf("Sorted array: ");
  printArray(arr, n);

  return 0;
}