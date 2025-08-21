//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LEN 1024
#define MILLION 1000000

void benchmark(const char *name, int size) {
  int i, j, k;
  char str[MAX_LEN];
  clock_t start, end;

  srand(time(NULL));

  for (i = 0; i < size; i++) {
    strcpy(str, "The quick brown fox jumps over the lazy dog");
    for (j = 0; j < i; j++) {
      str[j] = 'A' + (rand() % 26);
    }
    for (k = 0; k < i; k++) {
      str[k] = 'B' + (rand() % 26);
    }
    printf("%s\n", str);
  }

  start = clock();
  for (i = 0; i < size; i++) {
    strcpy(str, "The quick brown fox jumps over the lazy dog");
    for (j = 0; j < i; j++) {
      str[j] = 'A' + (rand() % 26);
    }
    for (k = 0; k < i; k++) {
      str[k] = 'B' + (rand() % 26);
    }
    printf("%s\n", str);
  }
  end = clock();

  printf("%s took %f milliseconds\n", name, (end - start) / MILLION);
}

int main() {
  benchmark("Small string", 10);
  benchmark("Medium string", 50);
  benchmark("Large string", 100);

  return 0;
}