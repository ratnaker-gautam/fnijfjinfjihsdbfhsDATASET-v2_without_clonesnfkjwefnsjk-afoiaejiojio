//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define PERCOLATION_THRESHOLD 0.5

typedef struct {
  int row;
  int col;
} coordinate_t;

void print_grid(int grid[GRID_SIZE][GRID_SIZE]) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

void randomize_grid(int grid[GRID_SIZE][GRID_SIZE]) {
  srand(time(NULL));
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

void percolation_simulator(int grid[GRID_SIZE][GRID_SIZE]) {
  int num_open_sites = 0;
  int num_percolated_sites = 0;

  while (num_open_sites < GRID_SIZE * GRID_SIZE) {
    coordinate_t coordinate;
    coordinate.row = rand() % GRID_SIZE;
    coordinate.col = rand() % GRID_SIZE;

    if (grid[coordinate.row][coordinate.col] == 0) {
      num_open_sites++;
      grid[coordinate.row][coordinate.col] = 1;
    }

    if (num_open_sites > GRID_SIZE * PERCOLATION_THRESHOLD) {
      num_percolated_sites++;
      break;
    }
  }

  printf("Number of open sites: %d\n", num_open_sites);
  printf("Number of percolated sites: %d\n", num_percolated_sites);
}

int main() {
  int grid[GRID_SIZE][GRID_SIZE];
  randomize_grid(grid);
  print_grid(grid);
  percolation_simulator(grid);
  return 0;
}