//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// The size of the grid
#define GRID_SIZE 20

// The number of generations to simulate
#define GENERATIONS 100

// The probability of a cell being alive at the start of the simulation
#define ALIVE_PROBABILITY 0.5

// The grid
int grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid
void initialize_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Generate a random number between 0 and 1
      double r = (double)rand() / (double)RAND_MAX;

      // If the random number is less than the alive probability, then the cell is alive
      if (r < ALIVE_PROBABILITY) {
        grid[i][j] = 1;
      } else {
        grid[i][j] = 0;
      }
    }
  }
}

// Function to print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to count the number of alive neighbors of a cell
int count_alive_neighbors(int x, int y) {
  int count = 0;

  // Loop through the 8 cells around the cell at (x, y)
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      // Skip the cell at (x, y)
      if (i == 0 && j == 0) {
        continue;
      }

      // Get the coordinates of the neighboring cell
      int neighbor_x = x + i;
      int neighbor_y = y + j;

      // Wrap the coordinates around the grid if necessary
      if (neighbor_x < 0) {
        neighbor_x = GRID_SIZE - 1;
      } else if (neighbor_x >= GRID_SIZE) {
        neighbor_x = 0;
      }

      if (neighbor_y < 0) {
        neighbor_y = GRID_SIZE - 1;
      } else if (neighbor_y >= GRID_SIZE) {
        neighbor_y = 0;
      }

      // Check if the neighboring cell is alive
      if (grid[neighbor_x][neighbor_y] == 1) {
        count++;
      }
    }
  }

  return count;
}

// Function to update the grid
void update_grid() {
  // Create a temporary grid to store the new state of the grid
  int new_grid[GRID_SIZE][GRID_SIZE];

  // Loop through each cell in the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Count the number of alive neighbors of the cell
      int alive_neighbors = count_alive_neighbors(i, j);

      // Update the cell's state based on the number of alive neighbors
      if (grid[i][j] == 1) {
        // If the cell is alive, it will die if it has less than 2 or more than 3 alive neighbors
        if (alive_neighbors < 2 || alive_neighbors > 3) {
          new_grid[i][j] = 0;
        } else {
          new_grid[i][j] = 1;
        }
      } else {
        // If the cell is dead, it will come to life if it has exactly 3 alive neighbors
        if (alive_neighbors == 3) {
          new_grid[i][j] = 1;
        } else {
          new_grid[i][j] = 0;
        }
      }
    }
  }

  // Copy the new grid to the old grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = new_grid[i][j];
    }
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  initialize_grid();

  // Print the initial grid
  printf("Initial grid:\n");
  print_grid();

  // Update the grid for the specified number of generations
  for (int i = 0; i < GENERATIONS; i++) {
    update_grid();
  }

  // Print the final grid
  printf("\nFinal grid:\n");
  print_grid();

  return 0;
}