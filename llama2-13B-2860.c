//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SORT_MAX 1000

void sort_string(char *arr[], int n) {
  int i, j, m, t;
  char *p, *q;

  for (i = 0; i < n; i++) {
    p = arr[i];
    for (j = i + 1; j < n; j++) {
      q = arr[j];
      if (strcmp(p, q) > 0) {
        t = p;
        p = q;
        q = t;
      }
    }
    arr[i] = p;
  }
}

int main() {
  int n, i;
  char *arr[SORT_MAX];

  srand(time(NULL));

  for (i = 0; i < SORT_MAX; i++) {
    arr[i] = malloc(10);
    snprintf(arr[i], 10, "%d", i);
  }

  n = SORT_MAX / 2;
  sort_string(arr, n);

  for (i = 0; i < n; i++) {
    printf("%s\n", arr[i]);
  }

  free(arr[0]);
  free(arr[1]);
  free(arr[2]);
  free(arr[3]);

  return 0;
}