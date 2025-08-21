//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: all-encompassing
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_WIDTH 20
#define MAX_HEIGHT 20

#define WATER_CELL 1
#define EMPTY_CELL 0

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create a 2D array to store the water cells
  int **water_cells = (int**)malloc(MAX_WIDTH * sizeof(int*));
  for (int i = 0; i < MAX_WIDTH; i++) {
    water_cells[i] = (int*)malloc(MAX_HEIGHT * sizeof(int));
  }

  // Initialize the water cells
  for (int i = 0; i < MAX_WIDTH; i++) {
    for (int j = 0; j < MAX_HEIGHT; j++) {
      water_cells[i][j] = EMPTY_CELL;
    }
  }

  // Randomly fill some cells with water
  for (int i = 0; i < MAX_WIDTH; i++) {
    for (int j = 0; j < MAX_HEIGHT; j++) {
      if (rand() % 5 == 0) {
        water_cells[i][j] = WATER_CELL;
      }
    }
  }

  // Simulate the percolation process
  while (!is_percolation_complete(water_cells)) {
    // Iterate over the cells and check if they are full
    for (int i = 0; i < MAX_WIDTH; i++) {
      for (int j = 0; j < MAX_HEIGHT; j++) {
        if (water_cells[i][j] == WATER_CELL && is_cell_empty(water_cells, i, j)) {
          // Fill the cell and its neighbors
          fill_cell(water_cells, i, j);
        }
      }
    }
  }

  // Print the final water cells
  for (int i = 0; i < MAX_WIDTH; i++) {
    for (int j = 0; j < MAX_HEIGHT; j++) {
      printf("%d ", water_cells[i][j]);
    }
    printf("\n");
  }

  // Free the memory
  for (int i = 0; i < MAX_WIDTH; i++) {
    free(water_cells[i]);
  }
  free(water_cells);

  return 0;
}

// Functions to simulate the percolation process

int is_percolation_complete(int **water_cells) {
  // Check if all cells are full
  for (int i = 0; i < MAX_WIDTH; i++) {
    for (int j = 0; j < MAX_HEIGHT; j++) {
      if (water_cells[i][j] == EMPTY_CELL) {
        return 0;
      }
    }
  }

  return 1;
}

int is_cell_empty(int **water_cells, int x, int y) {
  // Check if the cell is empty
  return water_cells[x][y] == EMPTY_CELL;
}

void fill_cell(int **water_cells, int x, int y) {
  // Fill the cell and its neighbors
  water_cells[x][y] = WATER_CELL;
  if (x > 0) water_cells[x - 1][y] = WATER_CELL;
  if (x < MAX_WIDTH - 1) water_cells[x + 1][y] = WATER_CELL;
  if (y > 0) water_cells[x][y - 1] = WATER_CELL;
  if (y < MAX_HEIGHT - 1) water_cells[x][y + 1] = WATER_CELL;
}