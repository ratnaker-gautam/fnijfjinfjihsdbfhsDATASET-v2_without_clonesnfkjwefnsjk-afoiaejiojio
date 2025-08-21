//Gemma-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

void bucket_sort(int **arr, int n) {
  int i, j, k, bucket_size, min, max, **buckets = NULL;

  min = arr[0][0];
  max = arr[0][0];
  for (i = 0; i < n; i++) {
    min = arr[i][0] < min ? arr[i][0] : min;
    max = arr[i][0] > max ? arr[i][0] : max;
  }

  bucket_size = (max - min) / MAX_SIZE + 1;
  buckets = (int **)malloc(bucket_size * sizeof(int *));
  for (i = 0; i < bucket_size; i++) {
    buckets[i] = (int *)malloc(n * sizeof(int));
  }

  for (i = 0; i < n; i++) {
    buckets[arr[i][0] - min] [arr[i][1]] = arr[i];
  }

  int **res = (int **)malloc(n * sizeof(int *));
  for (i = 0; i < n; i++) {
    res[i] = buckets[arr[i][0] - min] [arr[i][1]];
  }

  free(buckets);
  return res;
}

int main() {
  int n, i, j, **arr = NULL;

  printf("Enter the number of elements: ");
  scanf("%d", &n);

  arr = (int **)malloc(n * sizeof(int *));
  for (i = 0; i < n; i++) {
    arr[i] = (int *)malloc(2 * sizeof(int));
  }

  printf("Enter the elements: ");
  for (i = 0; i < n; i++) {
    scanf("%d %d", &arr[i][0], &arr[i][1]);
  }

  bucket_sort(arr, n);

  printf("The sorted elements: ");
  for (i = 0; i < n; i++) {
    printf("%d %d ", arr[i][0], arr[i][1]);
  }

  free(arr);
  return 0;
}