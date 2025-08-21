//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Create a grid of size SIZE x SIZE
int grid[SIZE][SIZE];

// Initialize the grid to be empty
void init_grid() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      grid[i][j] = 0;
    }
  }
}

// Open a site at the given coordinates
void open_site(int x, int y) {
  grid[x][y] = 1;
}

// Check if a site is open
int is_open(int x, int y) {
  return grid[x][y] == 1;
}

// Check if a site is blocked
int is_blocked(int x, int y) {
  return grid[x][y] == 0;
}

// Check if a site is on the left edge
int is_left_edge(int x) {
  return x == 0;
}

// Check if a site is on the right edge
int is_right_edge(int x) {
  return x == SIZE - 1;
}

// Check if a site is on the top edge
int is_top_edge(int y) {
  return y == 0;
}

// Check if a site is on the bottom edge
int is_bottom_edge(int y) {
  return y == SIZE - 1;
}

// Check if a site is on the edge
int is_edge(int x, int y) {
  return is_left_edge(x) || is_right_edge(x) || is_top_edge(y) || is_bottom_edge(y);
}

// Get the number of open sites in the grid
int get_num_open_sites() {
  int num_open_sites = 0;
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (is_open(i, j)) {
        num_open_sites++;
      }
    }
  }
  return num_open_sites;
}

// Print the grid
void print_grid() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the grid
  init_grid();

  // Open a random number of sites
  int num_sites_to_open = rand() % (SIZE * SIZE);
  for (int i = 0; i < num_sites_to_open; i++) {
    int x = rand() % SIZE;
    int y = rand() % SIZE;
    open_site(x, y);
  }

  // Print the grid
  print_grid();

  // Get the number of open sites
  int num_open_sites = get_num_open_sites();

  // Print the number of open sites
  printf("Number of open sites: %d\n", num_open_sites);

  return 0;
}