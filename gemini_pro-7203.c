//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Function to sort an array using bucket sort
void bucketSort(int arr[], int n) {
  // Create n empty buckets
  int buckets[n];
  for (int i = 0; i < n; i++) {
    buckets[i] = 0;
  }

  // Insert elements into buckets
  for (int i = 0; i < n; i++) {
    int bucketIndex = arr[i] / n;
    buckets[bucketIndex]++;
  }

  // Sort elements in each bucket
  for (int i = 0; i < n; i++) {
    while (buckets[i] > 0) {
      int bucketIndex = i;
      while (arr[bucketIndex] / n != i) {
        bucketIndex++;
      }
      int temp = arr[bucketIndex];
      arr[bucketIndex] = arr[bucketIndex - 1];
      arr[bucketIndex - 1] = temp;
      buckets[i]--;
    }
  }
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
  int arr[] = {5, 3, 1, 7, 4, 1, 2, 8, 6};
  int n = sizeof(arr) / sizeof(arr[0]);

  printf("Unsorted array: ");
  printArray(arr, n);

  bucketSort(arr, n);

  printf("Sorted array: ");
  printArray(arr, n);

  return 0;
}