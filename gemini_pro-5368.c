//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>

#define SIZE 50  // Size of the grid
#define P 0.5    // Probability of a site being open

// Function prototypes
void create_grid(int grid[SIZE][SIZE]);
void print_grid(int grid[SIZE][SIZE]);
bool is_open(int grid[SIZE][SIZE], int row, int col);
void open_site(int grid[SIZE][SIZE], int row, int col);
bool is_full(int grid[SIZE][SIZE]);

int main() {
  srand(time(NULL));  // Initialize random number generator

  // Create a grid
  int grid[SIZE][SIZE];
  create_grid(grid);

  // Print the initial grid
  printf("Initial grid:\n");
  print_grid(grid);

  // Open sites randomly until the grid percolates
  while (!is_full(grid)) {
    // Choose a random site
    int row = rand() % SIZE;
    int col = rand() % SIZE;

    // Open the site if it is closed
    if (!is_open(grid, row, col)) {
      open_site(grid, row, col);
    }
  }

  // Print the final grid
  printf("Final grid:\n");
  print_grid(grid);

  return 0;
}

// Function to create a grid
void create_grid(int grid[SIZE][SIZE]) {
  for (int row = 0; row < SIZE; row++) {
    for (int col = 0; col < SIZE; col++) {
      // Generate a random number between 0 and 1
      double r = (double)rand() / RAND_MAX;

      // If the random number is less than p, then the site is open
      if (r < P) {
        grid[row][col] = 1;
      } else {
        grid[row][col] = 0;
      }
    }
  }
}

// Function to print a grid
void print_grid(int grid[SIZE][SIZE]) {
  for (int row = 0; row < SIZE; row++) {
    for (int col = 0; col < SIZE; col++) {
      printf("%d ", grid[row][col]);
    }
    printf("\n");
  }
}

// Function to check if a site is open
bool is_open(int grid[SIZE][SIZE], int row, int col) {
  return grid[row][col] == 1;
}

// Function to open a site
void open_site(int grid[SIZE][SIZE], int row, int col) {
  grid[row][col] = 1;
}

// Function to check if the grid percolates
bool is_full(int grid[SIZE][SIZE]) {
  // Check if the top row has any open sites
  for (int col = 0; col < SIZE; col++) {
    if (is_open(grid, 0, col)) {
      return true;
    }
  }

  // Check if the bottom row has any open sites
  for (int col = 0; col < SIZE; col++) {
    if (is_open(grid, SIZE - 1, col)) {
      return true;
    }
  }

  // Check if the left column has any open sites
  for (int row = 0; row < SIZE; row++) {
    if (is_open(grid, row, 0)) {
      return true;
    }
  }

  // Check if the right column has any open sites
  for (int row = 0; row < SIZE; row++) {
    if (is_open(grid, row, SIZE - 1)) {
      return true;
    }
  }

  // If none of the edges have any open sites, then the grid does not percolate
  return false;
}