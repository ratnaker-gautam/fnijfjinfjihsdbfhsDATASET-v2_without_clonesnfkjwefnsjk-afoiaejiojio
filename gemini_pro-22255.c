//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: sophisticated
/*
 * Percolation Simulator: A Cosmic Adventure
 * Immerse yourself in the enigmatic realm of percolation theory!
 * This simulator unveils the secrets of fluid flow through random
 * networks, guiding you through the interstellar maze of porosity.
 */

#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Initialize the galactic grid
#define GRID_SIZE 100
char grid[GRID_SIZE][GRID_SIZE];

// The enigmatic galactic fluid
#define FLUID '#'

int main(void) {
  // Seed the cosmic randomness
  srand(time(NULL));

  // Construct the boundless celestial tapestry
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = (rand() % 2) ? ' ' : FLUID;
    }
  }

  // Prepare for the fluidic invasion
  int fluid_count = 0;

  // The fluid's celestial dance
  for (int i = 0; i < GRID_SIZE; i++) {
    // Traverse the galactic columns
    for (int j = 0; j < GRID_SIZE; j++) {
      // If the grid cell harbors the cosmic fluid
      if (grid[i][j] == FLUID) {
        fluid_count++;
        // A cosmic flood ensues, spreading the fluid's essence
        grid[i][j] = '*';
        flood(i, j);
      }
    }
  }

  // Report the fluid's cosmic conquest
  printf("Interstellar percolation report:\n");
  printf("Fluid cells: %d\n", fluid_count);

  return 0;
}

/*
 * The ethereal fluid's journey through the galactic grid
 */
void flood(int row, int col) {
  // Validate the fluid's path
  if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE) {
    return;
  }

  // Mark the grid cell as visited by the enigmatic fluid
  grid[row][col] = '*';

  // Propagate the fluid's celestial essence to its cosmic neighbors
  flood(row - 1, col);
  flood(row + 1, col);
  flood(row, col - 1);
  flood(row, col + 1);
}