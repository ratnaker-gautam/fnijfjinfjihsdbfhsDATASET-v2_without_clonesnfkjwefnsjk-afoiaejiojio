//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: thoughtful
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20

#define ALIVE 1
#define DEAD 0

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create the game grid
  int grid[GRID_SIZE][GRID_SIZE] = {DEAD, DEAD, ALIVE, DEAD, DEAD, DEAD, DEAD, DEAD, ALIVE, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD};

  // Simulate the game of life
  for (int generation = 0; generation < 10; generation++) {
    // Calculate the next generation of the game grid
    int next_grid[GRID_SIZE][GRID_SIZE] = {DEAD, DEAD, ALIVE, DEAD, DEAD, DEAD, DEAD, DEAD, ALIVE, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD, DEAD};

    // Iterate over the grid cells
    for (int r = 0; r < GRID_SIZE; r++) {
      for (int c = 0; c < GRID_SIZE; c++) {
        // Calculate the number of alive neighbors
        int num_alive_neighbors = 0;
        for (int dr = -1; dr <= 1; dr++) {
          for (int dc = -1; dc <= 1; dc++) {
            if (r + dr >= 0 && r + dr < GRID_SIZE && c + dc >= 0 && c + dc < GRID_SIZE && grid[r + dr][c + dc] == ALIVE) {
              num_alive_neighbors++;
            }
          }
        }

        // Apply the rules of survival
        if (grid[r][c] == ALIVE) {
          if (num_alive_neighbors < 2 || num_alive_neighbors > 3) {
            next_grid[r][c] = DEAD;
          }
        } else if (num_alive_neighbors == 3) {
          next_grid[r][c] = ALIVE;
        }
      }
    }

    // Copy the next generation grid to the current grid
    for (int r = 0; r < GRID_SIZE; r++) {
      for (int c = 0; c < GRID_SIZE; c++) {
        grid[r][c] = next_grid[r][c];
      }
    }
  }

  // Print the final game grid
  for (int r = 0; r < GRID_SIZE; r++) {
    for (int c = 0; c < GRID_SIZE; c++) {
      printf("%d ", grid[r][c]);
    }
    printf("\n");
  }

  return 0;
}