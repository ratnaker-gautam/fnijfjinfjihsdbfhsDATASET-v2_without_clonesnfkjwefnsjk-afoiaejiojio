//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: relaxed
#include <stdlib.h>
#include <stdio.h>

#define MAX_ELEMS 100
#define MAX_BUCKETS 10

int main() {
  int arr[MAX_ELEMS];
  int buckets[MAX_BUCKETS];
  int i, j, k, min, max, range;

  // generate random array
  for (i = 0; i < MAX_ELEMS; i++) {
    arr[i] = rand() % 100;
  }

  // find min and max
  min = arr[0];
  max = arr[0];
  for (i = 1; i < MAX_ELEMS; i++) {
    if (arr[i] < min)
      min = arr[i];
    if (arr[i] > max)
      max = arr[i];
  }

  // calculate range
  range = max - min + 1;

  // create buckets
  for (i = 0; i < MAX_BUCKETS; i++) {
    buckets[i] = 0;
  }

  // distribute elements into buckets
  for (i = 0; i < MAX_ELEMS; i++) {
    j = (arr[i] - min) / range * MAX_BUCKETS;
    buckets[j]++;
  }

  // sort each bucket
  for (i = 0; i < MAX_BUCKETS; i++) {
    k = 0;
    for (j = 0; j < MAX_ELEMS; j++) {
      if ((arr[j] - min) / range * MAX_BUCKETS == i) {
        arr[k++] = arr[j];
      }
    }
  }

  // print sorted array
  for (i = 0; i < MAX_ELEMS; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}