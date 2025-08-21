//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100
#define PROBABILITY 0.5
#define OPEN_SITE '.'
#define CLOSED_SITE '#'

// Create a grid of sites
char grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid
void initialize_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = (rand() < PROBABILITY * RAND_MAX) ? OPEN_SITE : CLOSED_SITE;
    }
  }
}

// Print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

// Check if a site is open
int is_open(int x, int y) {
  return grid[x][y] == OPEN_SITE;
}

// Check if a site is closed
int is_closed(int x, int y) {
  return grid[x][y] == CLOSED_SITE;
}

// Check if a site is on the top boundary
int is_top_boundary(int x) {
  return x == 0;
}

// Check if a site is on the bottom boundary
int is_bottom_boundary(int x) {
  return x == GRID_SIZE - 1;
}

// Check if a site is on the left boundary
int is_left_boundary(int y) {
  return y == 0;
}

// Check if a site is on the right boundary
int is_right_boundary(int y) {
  return y == GRID_SIZE - 1;
}

// Check if a site is on a boundary
int is_boundary(int x, int y) {
  return is_top_boundary(x) || is_bottom_boundary(x) || is_left_boundary(y) || is_right_boundary(y);
}

// Check if a site is connected to the top boundary
int is_connected_to_top(int x, int y) {
  if (x <= 0) {
    return 1;
  }
  return is_open(x - 1, y);
}

// Check if a site is connected to the bottom boundary
int is_connected_to_bottom(int x, int y) {
  if (x < GRID_SIZE - 1) {
    return is_connected_to_top(x + 1, y);
  }
  return 0;
}

// Check if a site is connected to the left boundary
int is_connected_to_left(int x, int y) {
  if (y == 0) {
    return 1;
  }
  return is_open(x, y - 1);
}

// Check if a site is connected to the right boundary
int is_connected_to_right(int x, int y) {
  if (y == GRID_SIZE - 1) {
    return 1;
  }
  return is_open(x, y + 1);
}

// Check if a site is connected to any boundary
int is_connected_to_boundary(int x, int y) {
  return is_connected_to_top(x, y) || is_connected_to_bottom(x, y) || is_connected_to_left(x, y) || is_connected_to_right(x, y);
}

// Perform the percolation simulation
void perform_simulation() {
  // Initialize the grid
  initialize_grid();

  // Print the initial grid
  printf("Initial grid:\n");
  print_grid();

  printf("\n");

  // Perform the simulation
  for (int x = 0; x < GRID_SIZE; x++) {
    for (int y = 0; y < GRID_SIZE; y++) {
      // If the site is open and not connected to any boundary, open it
      if (is_open(x, y) && !is_connected_to_boundary(x, y)) {
        grid[x][y] = OPEN_SITE;
      }
    }
  }

  // Print the final grid
  printf("Final grid:\n");
  print_grid();
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Perform the simulation
  perform_simulation();

  return 0;
}