//Gemma-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main() {
  int n, i, j, k, l, t, arr[MAX], bucket[MAX], count[MAX];
  time_t start, end;

  n = rand() % MAX;
  for (i = 0; i < n; i++) {
    arr[i] = rand() % MAX;
  }

  start = clock();
  bucket_sort(arr, n);
  end = clock();

  t = end - start;
  printf("Time taken: %d milliseconds\n", t);

  return 0;
}

void bucket_sort(int *arr, int n) {
  int i, j, k, l, bucket[MAX], count[MAX];

  for (i = 0; i < MAX; i++) {
    bucket[i] = 0;
    count[i] = 0;
  }

  for (i = 0; i < n; i++) {
    bucket[arr[i]]++;
  }

  for (i = 1; i < MAX; i++) {
    count[i] += count[i - 1];
  }

  int sorted[n];
  for (i = n - 1; i >= 0; i--) {
    sorted[count[arr[i]] - 1] = arr[i];
    count[arr[i]]--;
  }

  for (i = 0; i < n; i++) {
    arr[i] = sorted[i];
  }
}