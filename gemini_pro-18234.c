//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define PERCOLATION_THRESHOLD 0.592746

// Create a grid of cells, each of which can be either open or closed.
int grid[GRID_SIZE][GRID_SIZE];

// Function to open a cell at the given coordinates.
void open_cell(int x, int y) {
  if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE && grid[x][y] == 0) {
    grid[x][y] = 1;
  }
}

// Function to check if a cell is open.
int is_open(int x, int y) {
  return grid[x][y] == 1;
}

// Function to check if a cell is closed.
int is_closed(int x, int y) {
  return grid[x][y] == 0;
}

// Function to check if a cell is on the top edge of the grid.
int is_top_edge(int x, int y) {
  return y == 0;
}

// Function to check if a cell is on the bottom edge of the grid.
int is_bottom_edge(int x, int y) {
  return y == GRID_SIZE - 1;
}

// Function to check if a cell is on the left edge of the grid.
int is_left_edge(int x, int y) {
  return x == 0;
}

// Function to check if a cell is on the right edge of the grid.
int is_right_edge(int x, int y) {
  return x == GRID_SIZE - 1;
}

// Function to check if a cell is adjacent to an open cell.
int is_adjacent_to_open_cell(int x, int y) {
  return is_open(x - 1, y) || is_open(x + 1, y) || is_open(x, y - 1) || is_open(x, y + 1);
}

// Function to check if a cell is part of a cluster of open cells that reaches from the top to the bottom of the grid.
int is_part_of_top_to_bottom_cluster(int x, int y) {
  if (is_top_edge(x, y)) {
    return is_open(x, y);
  } else if (is_bottom_edge(x, y)) {
    return is_open(x, y) && is_part_of_top_to_bottom_cluster(x, y - 1);
  } else {
    return is_open(x, y) && (is_part_of_top_to_bottom_cluster(x - 1, y) || is_part_of_top_to_bottom_cluster(x + 1, y) || is_part_of_top_to_bottom_cluster(x, y - 1));
  }
}

// Function to check if a cell is part of a cluster of open cells that reaches from the left to the right of the grid.
int is_part_of_left_to_right_cluster(int x, int y) {
  if (is_left_edge(x, y)) {
    return is_open(x, y);
  } else if (is_right_edge(x, y)) {
    return is_open(x, y) && is_part_of_left_to_right_cluster(x - 1, y);
  } else {
    return is_open(x, y) && (is_part_of_left_to_right_cluster(x - 1, y) || is_part_of_left_to_right_cluster(x + 1, y) || is_part_of_left_to_right_cluster(x, y - 1) || is_part_of_left_to_right_cluster(x, y + 1));
  }
}

// Function to check if the grid percolates.
int does_grid_percolate() {
  for (int x = 0; x < GRID_SIZE; x++) {
    if (is_part_of_top_to_bottom_cluster(x, 0)) {
      return 1;
    }
  }
  return 0;
}

// Function to print the grid.
void print_grid() {
  for (int y = 0; y < GRID_SIZE; y++) {
    for (int x = 0; x < GRID_SIZE; x++) {
      printf("%d ", grid[x][y]);
    }
    printf("\n");
  }
}

int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Open a random number of cells.
  for (int i = 0; i < GRID_SIZE * GRID_SIZE * PERCOLATION_THRESHOLD; i++) {
    int x = rand() % GRID_SIZE;
    int y = rand() % GRID_SIZE;
    open_cell(x, y);
  }

  // Print the grid.
  print_grid();

  // Check if the grid percolates.
  int does_percolate = does_grid_percolate();

  // Print whether or not the grid percolates.
  printf("Does the grid percolate? %s\n", does_percolate ? "Yes" : "No");

  return 0;
}