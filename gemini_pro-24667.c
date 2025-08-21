//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 100

// Define the number of time steps
#define NUM_TIME_STEPS 1000

// Define the initial temperature
#define INITIAL_TEMPERATURE 20.0

// Define the temperature diffusion coefficient
#define DIFFUSION_COEFFICIENT 0.001

// Define the external temperature
#define EXTERNAL_TEMPERATURE 10.0

// Define the random temperature fluctuation
#define RANDOM_TEMPERATURE_FLUCTUATION 0.1

// Define the grid
double grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid
void initialize_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = INITIAL_TEMPERATURE;
    }
  }
}

// Update the grid
void update_grid() {
  // Calculate the temperature diffusion
  for (int i = 1; i < GRID_SIZE - 1; i++) {
    for (int j = 1; j < GRID_SIZE - 1; j++) {
      grid[i][j] += DIFFUSION_COEFFICIENT * (grid[i + 1][j] + grid[i - 1][j] + grid[i][j + 1] + grid[i][j - 1] - 4 * grid[i][j]);
    }
  }

  // Apply the external temperature
  for (int i = 0; i < GRID_SIZE; i++) {
    grid[i][0] = EXTERNAL_TEMPERATURE;
    grid[i][GRID_SIZE - 1] = EXTERNAL_TEMPERATURE;
  }
  for (int j = 0; j < GRID_SIZE; j++) {
    grid[0][j] = EXTERNAL_TEMPERATURE;
    grid[GRID_SIZE - 1][j] = EXTERNAL_TEMPERATURE;
  }

  // Add random temperature fluctuation
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] += RANDOM_TEMPERATURE_FLUCTUATION * (2.0 * (double)rand() / RAND_MAX - 1.0);
    }
  }
}

// Print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%f ", grid[i][j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the grid
  initialize_grid();

  // Update the grid
  for (int i = 0; i < NUM_TIME_STEPS; i++) {
    update_grid();
  }

  // Print the grid
  print_grid();

  return 0;
}