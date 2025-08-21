//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define N 1000
#define M 100

void benchmark(int n, int m) {
  int i, j, k;
  char str[N];
  char str2[N];
  char str3[N];

  srand(time(NULL));

  for (i = 0; i < n; i++) {
    for (j = 0; j < m; j++) {
      str[i * m + j] = 'a' + (rand() % 26);
    }
  }

  for (i = 0; i < n; i++) {
    for (j = 0; j < m; j++) {
      str2[i * m + j] = str[i * m + j];
    }
  }

  for (i = 0; i < n; i++) {
    for (j = 0; j < m; j++) {
      str3[i * m + j] = str[i * m + j];
    }
  }

  clock_t start = clock();
  for (i = 0; i < n; i++) {
    for (j = 0; j < m; j++) {
      for (k = 0; k < m; k++) {
        str[i * m + j] = str3[i * m + k];
      }
    }
  }
  clock_t end = clock();
  double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
  printf("Time taken for %dx%d matrix transpose: %f seconds\n", n, m, time_taken);
}

int main() {
  benchmark(N, M);
  return 0;
}