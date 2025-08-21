//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <time.h>

// Define the size of the grid
#define GRID_SIZE 100

// Define the number of generations
#define GENERATIONS 1000

// Define the probability of a cell being alive
#define PROBABILITY_OF_LIFE 0.5

// Create a grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid
void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Generate a random number between 0 and 1
      double r = (double)rand() / (double)RAND_MAX;

      // If the random number is less than the probability of life, then the cell is alive
      if (r < PROBABILITY_OF_LIFE) {
        grid[i][j] = 1;
      } else {
        grid[i][j] = 0;
      }
    }
  }
}

// Print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Update the grid
void update_grid() {
  // Create a new grid to store the updated values
  int new_grid[GRID_SIZE][GRID_SIZE];

  // Iterate over each cell in the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Count the number of alive neighbors
      int num_alive_neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          // Make sure the neighbor is within the bounds of the grid
          if (i + k >= 0 && i + k < GRID_SIZE && j + l >= 0 && j + l < GRID_SIZE) {
            // Increment the number of alive neighbors if the neighbor is alive
            if (grid[i + k][j + l] == 1) {
              num_alive_neighbors++;
            }
          }
        }
      }

      // Apply the rules of the Game of Life
      if (grid[i][j] == 1) {
        // If the cell is alive, it will stay alive if it has 2 or 3 alive neighbors
        if (num_alive_neighbors == 2 || num_alive_neighbors == 3) {
          new_grid[i][j] = 1;
        } else {
          // Otherwise, the cell will die
          new_grid[i][j] = 0;
        }
      } else {
        // If the cell is dead, it will come to life if it has exactly 3 alive neighbors
        if (num_alive_neighbors == 3) {
          new_grid[i][j] = 1;
        } else {
          // Otherwise, the cell will stay dead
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

// Calculate the mean and standard deviation of the number of alive cells
void calculate_statistics() {
  // Calculate the mean
  double mean = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      mean += grid[i][j];
    }
  }
  mean /= (GRID_SIZE * GRID_SIZE);

  // Calculate the standard deviation
  double std_dev = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      std_dev += pow(grid[i][j] - mean, 2);
    }
  }
  std_dev = sqrt(std_dev / (GRID_SIZE * GRID_SIZE));

  // Print the mean and standard deviation
  printf("Mean: %f\n", mean);
  printf("Standard deviation: %f\n", std_dev);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Print the initial grid
  print_grid();

  // Update the grid for the specified number of generations
  for (int i = 0; i < GENERATIONS; i++) {
    update_grid();
  }

  // Print the final grid
  print_grid();

  // Calculate the mean and standard deviation of the number of alive cells
  calculate_statistics();

  return 0;
}