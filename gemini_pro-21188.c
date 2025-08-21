//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100

// The grid is represented as a 1D array of size GRID_SIZE*GRID_SIZE
int grid[GRID_SIZE*GRID_SIZE];

// Function to initialize the grid
void init_grid() {
  for (int i = 0; i < GRID_SIZE*GRID_SIZE; i++) {
    grid[i] = 0;
  }
}

// Function to open a site at the given coordinates
void open_site(int x, int y) {
  grid[x + y*GRID_SIZE] = 1;
}

// Function to check if a site is open at the given coordinates
int is_site_open(int x, int y) {
  return grid[x + y*GRID_SIZE] == 1;
}

// Function to check if the grid percolates
int does_grid_percolate() {
  // Check if there is a path of open sites from the top to the bottom of the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_site_open(i, 0)) {
      // If there is a path from the top, check if there is a path to the bottom
      for (int j = 0; j < GRID_SIZE; j++) {
        if (is_site_open(i, j)) {
          return 1;
        }
      }
    }
  }

  // If there is no path from the top to the bottom, the grid does not percolate
  return 0;
}

// Function to print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d", is_site_open(i, j));
    }
    printf("\n");
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Open a random number of sites
  int num_sites = rand() % (GRID_SIZE*GRID_SIZE);
  for (int i = 0; i < num_sites; i++) {
    int x = rand() % GRID_SIZE;
    int y = rand() % GRID_SIZE;
    open_site(x, y);
  }

  // Print the grid
  print_grid();

  // Check if the grid percolates
  if (does_grid_percolate()) {
    printf("The grid percolates!\n");
  } else {
    printf("The grid does not percolate.\n");
  }

  return 0;
}