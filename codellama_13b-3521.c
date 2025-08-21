//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GRID_SIZE 100
#define MAX_ITERATIONS 1000

typedef struct {
  int row;
  int col;
} coordinate_t;

int grid[MAX_GRID_SIZE][MAX_GRID_SIZE];

int is_full(int row, int col) {
  return grid[row][col] == 1;
}

int is_empty(int row, int col) {
  return grid[row][col] == 0;
}

void fill_grid() {
  for (int i = 0; i < MAX_GRID_SIZE; i++) {
    for (int j = 0; j < MAX_GRID_SIZE; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

void print_grid() {
  for (int i = 0; i < MAX_GRID_SIZE; i++) {
    for (int j = 0; j < MAX_GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

void percolation_simulation() {
  fill_grid();
  print_grid();

  int percolated = 0;
  for (int i = 0; i < MAX_ITERATIONS; i++) {
    int row = rand() % MAX_GRID_SIZE;
    int col = rand() % MAX_GRID_SIZE;

    if (is_empty(row, col)) {
      grid[row][col] = 1;
      percolated = 1;
    }
  }

  if (percolated) {
    printf("The system percolates after %d iterations.\n", MAX_ITERATIONS);
  } else {
    printf("The system does not percolate after %d iterations.\n", MAX_ITERATIONS);
  }
}

int main() {
  srand(time(NULL));
  percolation_simulation();
  return 0;
}