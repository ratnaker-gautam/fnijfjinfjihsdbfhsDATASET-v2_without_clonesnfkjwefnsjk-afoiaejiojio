//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: artistic
// Artistic Percolation Simulator
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define N 100
#define M 100
#define P 0.1

void print_grid(int grid[N][M]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < M; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

void random_fill(int grid[N][M]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < M; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

bool is_percolated(int grid[N][M]) {
  for (int i = 0; i < N; i++) {
    if (grid[i][0] == 1) {
      return true;
    }
  }
  return false;
}

void percolation_step(int grid[N][M]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < M; j++) {
      if (grid[i][j] == 1) {
        int count = 0;
        if (i > 0 && grid[i-1][j] == 1) {
          count++;
        }
        if (i < N-1 && grid[i+1][j] == 1) {
          count++;
        }
        if (j > 0 && grid[i][j-1] == 1) {
          count++;
        }
        if (j < M-1 && grid[i][j+1] == 1) {
          count++;
        }
        if (count > 1) {
          grid[i][j] = 2;
        }
      }
    }
  }
}

int main() {
  int grid[N][M];
  random_fill(grid);
  print_grid(grid);
  printf("\n");

  while (!is_percolated(grid)) {
    percolation_step(grid);
    print_grid(grid);
    printf("\n");
  }

  return 0;
}