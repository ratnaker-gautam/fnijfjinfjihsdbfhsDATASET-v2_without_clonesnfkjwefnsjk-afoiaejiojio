//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: surrealist
// A Surrealist Percolation Simulation

#include <stdio.h>
#include <stdlib.h>

// Grid dimensions
#define WIDTH 10
#define HEIGHT 10

// Number of iterations
#define ITERATIONS 100

// Probability of site being open
#define PROBABILITY 0.5

// Grid of sites
int grid[WIDTH][HEIGHT];

// Function to open a site
void open_site(int x, int y) {
  if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && !grid[x][y]) {
    grid[x][y] = 1;
  }
}

// Function to check if a site is open
int is_open(int x, int y) {
  return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[x][y];
}

// Function to check if a site is percolating
int is_percolating() {
  for (int x = 0; x < WIDTH; x++) {
    if (is_open(x, 0)) {
      for (int y = 0; y < HEIGHT; y++) {
        if (is_open(x, y)) {
          return 1;
        }
      }
    }
  }
  return 0;
}

// Function to print the grid
void print_grid() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%d ", grid[x][y]);
    }
    printf("\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Open sites randomly
  for (int i = 0; i < ITERATIONS; i++) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    open_site(x, y);
  }

  // Print the grid
  print_grid();

  // Check if the system is percolating
  if (is_percolating()) {
    printf("The system is percolating.\n");
  } else {
    printf("The system is not percolating.\n");
  }

  return 0;
}