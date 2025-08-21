//Gemma-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUCKETS 10

void bucket_sort(int *arr, int n) {
  int i, j, k, bucket_num, bucket_size[MAX_BUCKETS], *bucket_arr[MAX_BUCKETS];

  // Allocate memory for buckets
  for (i = 0; i < MAX_BUCKETS; i++) {
    bucket_arr[i] = (int *)malloc(n * sizeof(int));
    bucket_size[i] = 0;
  }

  // Distribute elements among buckets
  for (i = 0; i < n; i++) {
    bucket_num = arr[i] % MAX_BUCKETS;
    bucket_size[bucket_num]++;
    bucket_arr[bucket_num][bucket_size[bucket_num] - 1] = arr[i];
  }

  // Merge buckets
  for (i = 0; i < MAX_BUCKETS; i++) {
    j = 0;
    while (bucket_size[i] > 0) {
      k = bucket_arr[i][j];
      arr[k] = bucket_arr[i][j];
      bucket_size[i]--;
      j++;
    }
  }

  // Free memory for buckets
  for (i = 0; i < MAX_BUCKETS; i++) {
    free(bucket_arr[i]);
  }
}

int main() {
  int arr[] = {10, 7, 8, 9, 1, 5, 3, 2, 4, 6};
  int n = sizeof(arr) / sizeof(int);

  bucket_sort(arr, n);

  printf("Sorted array:");
  for (int i = 0; i < n; i++) {
    printf(" %d", arr[i]);
  }

  printf("\n");

  return 0;
}