//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: modular
#include <stdlib.h>
#include <time.h>

#define DIM 20

// Define a grid of cells
int grid[DIM][DIM];

// Define the percolating molecule
int molecule[DIM][DIM];

// Initialize the grid
void init_grid() {
  for (int i = 0; i < DIM; i++) {
    for (int j = 0; j < DIM; j++) {
      grid[i][j] = 0;
    }
  }
}

// Randomly activate cells
void activate_cells() {
  for (int i = 0; i < DIM; i++) {
    for (int j = 0; j < DIM; j++) {
      molecule[i][j] = rand() % 2;
    }
  }
}

// Percolation process
void percolate() {
  for (int i = 0; i < DIM; i++) {
    for (int j = 0; j < DIM; j++) {
      if (molecule[i][j] && grid[i][j] == 0) {
        grid[i][j] = 1;
        if (i > 0) grid[i - 1][j] = 1;
        if (i < DIM - 1) grid[i + 1][j] = 1;
        if (j > 0) grid[i][j - 1] = 1;
        if (j < DIM - 1) grid[i][j + 1] = 1;
      }
    }
  }
}

// Display the results
void display() {
  for (int i = 0; i < DIM; i++) {
    for (int j = 0; j < DIM; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

int main() {
  init_grid();
  activate_cells();
  percolate();
  display();

  return 0;
}