//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Bucket sort function
void bucketSort(float arr[], int n) {
  // Create n empty buckets
  float buckets[n][2];
  for (int i = 0; i < n; i++) {
    buckets[i][0] = 0;
    buckets[i][1] = 0;
  }

  // Find the maximum and minimum values in the array
  float max = arr[0];
  float min = arr[0];
  for (int i = 1; i < n; i++) {
    if (arr[i] > max)
      max = arr[i];
    if (arr[i] < min)
      min = arr[i];
  }

  // Calculate the range of each bucket
  float range = (max - min) / n;

  // Distribute the elements into the buckets
  for (int i = 0; i < n; i++) {
    int bucketIndex = floor((arr[i] - min) / range);
    buckets[bucketIndex][0]++;
    buckets[bucketIndex][1] += arr[i];
  }

  // Sort the elements in each bucket
  for (int i = 0; i < n; i++) {
    if (buckets[i][0] > 0) {
      float bucketAvg = buckets[i][1] / buckets[i][0];
      arr[i] = bucketAvg;
    }
  }
}

// Print the array
void printArray(float arr[], int n) {
  for (int i = 0; i < n; i++) {
    printf("%f ", arr[i]);
  }
  printf("\n");
}

// Main function
int main() {
  // Generate a random array of floats
  int n = 100;
  float arr[n];
  for (int i = 0; i < n; i++) {
    arr[i] = (float)rand() / (float)RAND_MAX;
  }

  // Print the unsorted array
  printf("Unsorted array:\n");
  printArray(arr, n);

  // Sort the array using bucket sort
  bucketSort(arr, n);

  // Print the sorted array
  printf("Sorted array:\n");
  printArray(arr, n);

  return 0;
}