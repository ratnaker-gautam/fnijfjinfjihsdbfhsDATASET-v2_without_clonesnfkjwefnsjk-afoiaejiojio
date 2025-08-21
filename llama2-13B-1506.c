//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 42

void magic_square(int size) {
  int i, j, k, sum;
  int *arr;

  if (size < 1 || size > 10) {
    printf("Invalid size. Must be between 1 and 10.\n");
    return;
  }

  arr = calloc(size, sizeof(int));
  if (!arr) {
    printf("Memory allocation failed.\n");
    return;
  }

  for (i = 0; i < size; i++) {
    arr[i] = i * MAGIC_NUMBER;
  }

  for (i = 0; i < size; i++) {
    sum = 0;
    for (j = 0; j < size; j++) {
      if (i != j) {
        sum += arr[i] * arr[j];
      }
    }
    if (sum > MAGIC_NUMBER) {
      printf("Invalid magic square. Sum is too large.\n");
      return;
    }
  }

  for (i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  free(arr);
}

int main() {
  srand(time(NULL));
  int size = rand() % 10 + 1;
  magic_square(size);
  return 0;
}