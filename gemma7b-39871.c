//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: Alan Turing
#include <stdlib.h>

#define WIDTH 50
#define HEIGHT 50

int main() {
  int **arr = (int**)malloc(HEIGHT * sizeof(int*));
  for (int i = 0; i < HEIGHT; i++) {
    arr[i] = (int*)malloc(WIDTH * sizeof(int));
  }

  for (int r = 0; r < HEIGHT; r++) {
    for (int c = 0; c < WIDTH; c++) {
      arr[r][c] = rand() % 2;
    }
  }

  int iterations = 0;
  while (!isPercolation(arr)) {
    iterations++;
    percolation(arr);
  }

  printf("Number of iterations: %d\n", iterations);

  for (int r = 0; r < HEIGHT; r++) {
    free(arr[r]);
  }
  free(arr);

  return 0;
}

int isPercolation(int **arr) {
  for (int r = 0; r < HEIGHT; r++) {
    for (int c = 0; c < WIDTH; c++) {
      if (arr[r][c] == 1 && (r == 0 || arr[r-1][c] == 0)) {
        return 0;
      }
    }
  }

  return 1;
}

void percolation(int **arr) {
  for (int r = 0; r < HEIGHT; r++) {
    for (int c = 0; c < WIDTH; c++) {
      if (arr[r][c] == 1) {
        arr[r][c] = 2;
        if (r > 0) arr[r-1][c] = 2;
        if (c > 0) arr[r][c-1] = 2;
      }
    }
  }
}