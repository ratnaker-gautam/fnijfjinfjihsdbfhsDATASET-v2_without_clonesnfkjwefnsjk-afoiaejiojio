//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: creative
// Diseased Life, a COVID-inspired Game of Life

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100
#define MAX_GENERATIONS 1000

// Grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Probability a cell will be infected
double infection_rate = 0.01;

// Probability an infected cell will recover
double recovery_rate = 0.05;

// Probability an infected cell will die
double mortality_rate = 0.01;

// Spawn a new grid with random cells
void spawn_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

// Simulate a single generation
void simulate_generation() {
  // Create a temporary grid to store the next generation
  int next_grid[GRID_SIZE][GRID_SIZE];
  
  // Iterate over each cell
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      // Calculate the number of infected neighbors
      int infected_neighbors = 0;
      for (int di = -1; di <= 1; di++) {
        for (int dj = -1; dj <= 1; dj++) {
          if (di == 0 && dj == 0) continue;  // Skip the cell itself
          int neighbor_i = (i + di + GRID_SIZE) % GRID_SIZE;
          int neighbor_j = (j + dj + GRID_SIZE) % GRID_SIZE;
          if (grid[neighbor_i][neighbor_j] == 1) infected_neighbors++;
        }
      }
      
      // Apply the rules of the game
      next_grid[i][j] = grid[i][j];  // Default: cell remains unchanged
      if (grid[i][j] == 0 && infected_neighbors > 0) {
        // Susceptible cell becomes infected
        next_grid[i][j] = 1;
      } else if (grid[i][j] == 1) {
        // Infected cell has a chance to recover or die
        if ((double)rand() / RAND_MAX < recovery_rate) {
          // Cell recovers
          next_grid[i][j] = 0;
        } else if ((double)rand() / RAND_MAX < mortality_rate) {
          // Cell dies
          next_grid[i][j] = -1;
        }
      }
    }
  }
  
  // Copy the next generation to the current grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = next_grid[i][j];
    }
  }
}

// Print the grid to the console
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (grid[i][j] == 0) {
        printf(" ");  // Susceptible cell
      } else if (grid[i][j] == 1) {
        printf("x");  // Infected cell
      } else {
        printf(" ");  // Dead cell
      }
    }
    printf("\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));
  
  // Spawn a new grid
  spawn_grid();
  
  // Simulate the game of life
  for (int generation = 0; generation < MAX_GENERATIONS; generation++) {
    simulate_generation();
    
    // Print the grid every 10 generations
    if (generation % 10 == 0) {
      print_grid();
      printf("\nGeneration %d\n", generation);
    }
  }
  
  return 0;
}