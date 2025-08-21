//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: portable
/*
 * game_of_life.c
 *
 * A simple implementation of the Game of Life in C.
 *
 * This program is written in a portable style and can be compiled
 * with any C compiler.
 *
 * Usage:
 * ./game_of_life [grid_size]
 *
 * where grid_size is the number of cells on each side of the grid.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of cells on each side of the grid
#define GRID_SIZE 32

// Define the number of cells that must be alive to be considered
// a live cell in the next generation
#define ALIVE_THRESHOLD 3

// Define the number of cells that must be alive to be considered
// a dead cell in the next generation
#define DEAD_THRESHOLD 3

// Define the number of generations to simulate
#define NUM_GENERATIONS 100

// Define the grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Define the number of cells that are alive in each generation
int alive_cells[NUM_GENERATIONS];

// Define the number of cells that are dead in each generation
int dead_cells[NUM_GENERATIONS];

// Function to initialize the grid with random cells
void init_grid(int grid[GRID_SIZE][GRID_SIZE]) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

// Function to print the grid
void print_grid(int grid[GRID_SIZE][GRID_SIZE]) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to calculate the number of alive and dead cells in a generation
void count_cells(int grid[GRID_SIZE][GRID_SIZE], int alive_cells[], int dead_cells[]) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (grid[i][j] == 1) {
        alive_cells[i]++;
      } else {
        dead_cells[i]++;
      }
    }
  }
}

// Function to calculate the next generation
void next_generation(int grid[GRID_SIZE][GRID_SIZE]) {
  int new_grid[GRID_SIZE][GRID_SIZE];
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      int alive_neighbors = 0;
      int dead_neighbors = 0;
      for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
          if (x == 0 && y == 0) {
            continue;
          }
          int neighbor_i = (i + x + GRID_SIZE) % GRID_SIZE;
          int neighbor_j = (j + y + GRID_SIZE) % GRID_SIZE;
          if (grid[neighbor_i][neighbor_j] == 1) {
            alive_neighbors++;
          } else {
            dead_neighbors++;
          }
        }
      }
      if (grid[i][j] == 1) {
        if (alive_neighbors >= ALIVE_THRESHOLD && dead_neighbors >= DEAD_THRESHOLD) {
          new_grid[i][j] = 1;
        } else {
          new_grid[i][j] = 0;
        }
      } else {
        if (alive_neighbors < ALIVE_THRESHOLD && dead_neighbors < DEAD_THRESHOLD) {
          new_grid[i][j] = 1;
        } else {
          new_grid[i][j] = 0;
        }
      }
    }
  }
  memcpy(grid, new_grid, sizeof(int) * GRID_SIZE * GRID_SIZE);
}

// Function to simulate the Game of Life
void simulate(int grid[GRID_SIZE][GRID_SIZE]) {
  for (int i = 0; i < NUM_GENERATIONS; i++) {
    count_cells(grid, alive_cells, dead_cells);
    next_generation(grid);
  }
}

int main(int argc, char *argv[]) {
  // Initialize the grid with random cells
  srand(time(NULL));
  init_grid(grid);

  // Print the initial grid
  printf("Initial grid:\n");
  print_grid(grid);

  // Simulate the Game of Life
  simulate(grid);

  // Print the final grid
  printf("Final grid:\n");
  print_grid(grid);

  return 0;
}