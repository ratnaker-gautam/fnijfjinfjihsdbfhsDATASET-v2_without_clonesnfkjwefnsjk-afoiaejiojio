//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Grid dimensions
#define GRID_WIDTH  20
#define GRID_HEIGHT 20

// Percolation threshold (fraction of open sites required for percolation)
#define PERCOLATION_THRESHOLD 0.5

// Types of sites
#define SITE_CLOSED  0
#define SITE_OPEN    1
#define SITE_FLUID   2

// Function to initialize the grid
void init_grid(int grid[GRID_HEIGHT][GRID_WIDTH]) {
  for (int i = 0; i < GRID_HEIGHT; i++) {
    for (int j = 0; j < GRID_WIDTH; j++) {
      grid[i][j] = SITE_CLOSED;
    }
  }
}

// Function to print the grid
void print_grid(int grid[GRID_HEIGHT][GRID_WIDTH]) {
  for (int i = 0; i < GRID_HEIGHT; i++) {
    for (int j = 0; j < GRID_WIDTH; j++) {
      switch (grid[i][j]) {
        case SITE_CLOSED:
          printf(".");
          break;
        case SITE_OPEN:
          printf("o");
          break;
        case SITE_FLUID:
          printf("#");
          break;
      }
    }
    printf("\n");
  }
}

// Function to check if a site is open
int is_open(int grid[GRID_HEIGHT][GRID_WIDTH], int x, int y) {
  return grid[x][y] == SITE_OPEN;
}

// Function to check if a site is fluid-filled
int is_fluid(int grid[GRID_HEIGHT][GRID_WIDTH], int x, int y) {
  return grid[x][y] == SITE_FLUID;
}

// Function to open a site
void open_site(int grid[GRID_HEIGHT][GRID_WIDTH], int x, int y) {
  grid[x][y] = SITE_OPEN;
}

// Function to fill a site with fluid
void fill_site(int grid[GRID_HEIGHT][GRID_WIDTH], int x, int y) {
  grid[x][y] = SITE_FLUID;
}

// Function to check if the grid percolates
int does_percolate(int grid[GRID_HEIGHT][GRID_WIDTH]) {
  // Check if any of the top sites are open
  for (int j = 0; j < GRID_WIDTH; j++) {
    if (is_open(grid, 0, j)) {
      // Depth-first search to find a path to the bottom of the grid
      int stack[GRID_HEIGHT * GRID_WIDTH];
      int stack_size = 0;
      stack[stack_size++] = 0 * GRID_WIDTH + j;
      while (stack_size > 0) {
        int i = stack[--stack_size] / GRID_WIDTH;
        int j = stack[stack_size] % GRID_WIDTH;
        fill_site(grid, i, j);
        // Check if we have reached the bottom of the grid
        if (i == GRID_HEIGHT - 1) {
          return 1;
        }
        // Check if the neighboring sites are open
        if (i > 0 && is_open(grid, i - 1, j)) {
          stack[stack_size++] = (i - 1) * GRID_WIDTH + j;
        }
        if (j > 0 && is_open(grid, i, j - 1)) {
          stack[stack_size++] = i * GRID_WIDTH + j - 1;
        }
        if (j < GRID_WIDTH - 1 && is_open(grid, i, j + 1)) {
          stack[stack_size++] = i * GRID_WIDTH + j + 1;
        }
      }
    }
  }

  // No path to the bottom of the grid found
  return 0;
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create the grid
  int grid[GRID_HEIGHT][GRID_WIDTH];
  init_grid(grid);

  // Open sites randomly until the grid percolates
  int num_open_sites = 0;
  while (!does_percolate(grid)) {
    int x = rand() % GRID_HEIGHT;
    int y = rand() % GRID_WIDTH;
    if (!is_open(grid, x, y)) {
      open_site(grid, x, y);
      num_open_sites++;
    }
  }

  // Print the grid
  print_grid(grid);

  // Print the number of open sites
  printf("Number of open sites: %d\n", num_open_sites);

  // Print the fraction of open sites
  printf("Fraction of open sites: %f\n", (double)num_open_sites / (GRID_HEIGHT * GRID_WIDTH));

  return 0;
}