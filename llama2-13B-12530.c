//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size and the number of generations to run
#define GRID_SIZE 100
#define GENERATIONS 1000

// Define a structure to represent a cell in the grid
struct cell {
  int x; // Position of the cell in the grid
  int y;
  int alive; // True if the cell is alive, false otherwise
};

// Define an array to store the grid
struct cell grid[GRID_SIZE][GRID_SIZE];

// Define a function to update the grid based on the rules of the Game of Life
void update_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Calculate the number of alive neighbors for this cell
      int alive_neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 && l == 0) continue; // Don't count the current cell
          if (grid[i + k][j + l].alive) alive_neighbors++;
        }
      }

      // Update the cell's state based on the rules of the Game of Life
      if (alive_neighbors < 2 && alive_neighbors > 0) {
        grid[i][j].alive = 1 - grid[i][j].alive; // Live cells undergo a transition to death
      } else if (alive_neighbors == 2 && grid[i][j].alive) {
        grid[i][j].alive = 1; // Live cells with 2 alive neighbors stay alive
      } else {
        grid[i][j].alive = 0; // All other cells die
      }
    }
  }
}

// Define a function to print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j].alive);
    }
    printf("\n");
  }
}

int main() {
  // Initialize the grid with random values
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j].alive = (rand() % 2) ? 1 : 0;
    }
  }

  // Run the Game of Life for the specified number of generations
  for (int i = 0; i < GENERATIONS; i++) {
    update_grid();
  }

  // Print the final state of the grid
  print_grid();

  return 0;
}