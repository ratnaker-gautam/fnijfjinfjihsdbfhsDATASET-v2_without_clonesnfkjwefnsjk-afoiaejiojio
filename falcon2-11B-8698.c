//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_BUCKETS 100

int compare(const void *a, const void *b) {
  return (*(int*)a - *(int*)b);
}

void bucket_sort(int arr[], int n) {
  int i, j, k, buckets[MAX_BUCKETS], min_idx, max_idx;
  srand(time(NULL)); // Seed random number generator for reproducible results
  
  for (i = 0; i < MAX_BUCKETS; i++) {
    buckets[i] = 0;
  }
  
  min_idx = 0;
  max_idx = 0;
  
  for (i = 0; i < n; i++) {
    k = rand() % MAX_BUCKETS;
    while (buckets[k]!= 0) {
      k = rand() % MAX_BUCKETS;
    }
    buckets[k] = 1;
  }
  
  for (i = 0; i < n; i++) {
    k = buckets[rand() % MAX_BUCKETS];
    while (k!= 0) {
      arr[min_idx] = arr[i];
      min_idx++;
      k = buckets[rand() % MAX_BUCKETS];
    }
  }
  
  for (i = 0; i < n; i++) {
    arr[i] = arr[min_idx];
    min_idx++;
  }
}

int main() {
  int arr[] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
  int n = sizeof(arr) / sizeof(arr[0]);
  
  printf("Original array: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
  
  bucket_sort(arr, n);
  
  printf("Sorted array: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
  
  return 0;
}