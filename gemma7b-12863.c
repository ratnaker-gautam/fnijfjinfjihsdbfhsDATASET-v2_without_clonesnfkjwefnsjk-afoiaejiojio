//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: introspective
#include <stdlib.h>

int main() {
  int n = 10;
  int **arr = (int **)malloc(n * sizeof(int *));
  for (int i = 0; i < n; i++) {
    arr[i] = (int *)malloc(n * sizeof(int));
  }

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      arr[i][j] = 0;
    }
  }

  arr[5][5] = 1;
  arr[4][5] = 1;
  arr[4][6] = 1;

  percolation(arr, n);

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      printf("%d ", arr[i][j]);
    }
    printf("\n");
  }

  for (int i = 0; i < n; i++) {
    free(arr[i]);
  }
  free(arr);

  return 0;
}

void percolation(int **arr, int n) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      if (arr[i][j] == 1) {
        arr[i][j] = 2;
        if (i > 0) {
          arr[i - 1][j] = 2;
        }
        if (j > 0) {
          arr[i][j - 1] = 2;
        }
        if (i < n - 1) {
          arr[i + 1][j] = 2;
        }
        if (j < n - 1) {
          arr[i][j + 1] = 2;
        }
      }
    }
  }
}