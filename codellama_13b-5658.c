//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: medieval
// A unique C Game of Life example program in a medieval style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define NUM_CELLS (ROWS * COLS)

int main() {
  // Initialize a 10x10 grid of cells
  int grid[ROWS][COLS] = {0};

  // Set the initial conditions
  grid[0][0] = 1;
  grid[9][9] = 1;

  // Print the initial grid
  printf("Initial grid:\n");
  print_grid(grid);

  // Simulate the game of life for 100 generations
  for (int i = 0; i < 100; i++) {
    // Calculate the next generation
    calculate_next_generation(grid);

    // Print the current generation
    printf("Generation %d:\n", i + 1);
    print_grid(grid);
  }

  return 0;
}

// Calculates the next generation based on the current state of the grid
void calculate_next_generation(int grid[ROWS][COLS]) {
  // Iterate over each cell in the grid
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      // Calculate the number of living neighbors
      int num_neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (i + k < 0 || i + k >= ROWS || j + l < 0 || j + l >= COLS) {
            continue;
          }
          num_neighbors += grid[i + k][j + l];
        }
      }

      // Set the next state of the current cell
      if (grid[i][j] == 1) {
        if (num_neighbors < 2) {
          grid[i][j] = 0; // Underpopulation
        } else if (num_neighbors > 3) {
          grid[i][j] = 0; // Overpopulation
        }
      } else {
        if (num_neighbors == 3) {
          grid[i][j] = 1; // Reproduction
        }
      }
    }
  }
}

// Prints the current state of the grid
void print_grid(int grid[ROWS][COLS]) {
  // Iterate over each cell in the grid
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      // Print the current state of the cell
      printf("%c ", grid[i][j] ? 'X' : ' ');
    }
    printf("\n");
  }
}