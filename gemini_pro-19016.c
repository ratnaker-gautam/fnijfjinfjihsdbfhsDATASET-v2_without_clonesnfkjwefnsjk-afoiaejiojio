//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// The grid size is fixed at 20x20 for simplicity.
#define GRID_SIZE 20

// The probability of a site being open is also fixed at 0.5 for simplicity.
#define OPEN_PROBABILITY 0.5

// A site is either open or closed.
typedef enum {
  CLOSED,
  OPEN
} site_state;

// A grid is a 2D array of sites.
typedef struct {
  site_state grid[GRID_SIZE][GRID_SIZE];
} grid;

// Initialize the grid with all sites closed.
void initialize_grid(grid *g) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      g->grid[i][j] = CLOSED;
    }
  }
}

// Open a site with the given probability.
void open_site(grid *g, int i, int j) {
  if (drand48() < OPEN_PROBABILITY) {
    g->grid[i][j] = OPEN;
  }
}

// Print the grid to the console.
void print_grid(grid *g) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%c", g->grid[i][j] == OPEN ? 'O' : ' ');
    }
    printf("\n");
  }
  printf("\n");
}

// Check if the site at the given coordinates is open.
int is_open(grid *g, int i, int j) {
  return g->grid[i][j] == OPEN;
}

// Check if the site at the given coordinates is on the top edge of the grid.
int is_top_edge(int i) {
  return i == 0;
}

// Check if the site at the given coordinates is on the bottom edge of the grid.
int is_bottom_edge(int i) {
  return i == GRID_SIZE - 1;
}

// Check if the site at the given coordinates is on the left edge of the grid.
int is_left_edge(int j) {
  return j == 0;
}

// Check if the site at the given coordinates is on the right edge of the grid.
int is_right_edge(int j) {
  return j == GRID_SIZE - 1;
}

// Check if the site at the given coordinates is adjacent to any open sites.
int is_adjacent_to_open(grid *g, int i, int j) {
  for (int di = -1; di <= 1; di++) {
    for (int dj = -1; dj <= 1; dj++) {
      if (di == 0 && dj == 0) {
        continue;
      }
      if (is_open(g, i + di, j + dj)) {
        return 1;
      }
    }
  }
  return 0;
}

// Perform the percolation simulation.
int simulate_percolation(grid *g) {
  // Initialize the grid.
  initialize_grid(g);

  // Open the sites.
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      open_site(g, i, j);
    }
  }

  // Print the grid.
  print_grid(g);

  // Check if there is a path from the top to the bottom of the grid.
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_top_edge(i) && is_adjacent_to_open(g, i, 0)) {
      for (int j = 0; j < GRID_SIZE; j++) {
        if (is_bottom_edge(j) && is_adjacent_to_open(g, i, j)) {
          return 1;
        }
      }
    }
  }

  // No path from the top to the bottom of the grid was found.
  return 0;
}

int main() {
  // Create a grid.
  grid g;

  // Perform the percolation simulation.
  int percolates = simulate_percolation(&g);

  // Print the result.
  printf("The grid %s percolate.\n", percolates ? "does" : "does not");

  return 0;
}