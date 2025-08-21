//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10

// A grid cell can be either open or closed.
typedef enum {
  OPEN,
  CLOSED
} cell_state;

// A percolation grid is a 2D array of cells.
typedef struct {
  cell_state cells[GRID_SIZE][GRID_SIZE];
} grid;

// Initialize a grid with all cells closed.
void init_grid(grid *g) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      g->cells[i][j] = CLOSED;
    }
  }
}

// Open a single cell at the given coordinates.
void open_cell(grid *g, int x, int y) {
  g->cells[x][y] = OPEN;
}

// Check if a cell is open.
int is_open(grid *g, int x, int y) {
  return g->cells[x][y] == OPEN;
}

// Check if a cell is closed.
int is_closed(grid *g, int x, int y) {
  return g->cells[x][y] == CLOSED;
}

// Check if a cell is on the left edge of the grid.
int is_left_edge(int x) {
  return x == 0;
}

// Check if a cell is on the right edge of the grid.
int is_right_edge(int x) {
  return x == GRID_SIZE - 1;
}

// Check if a cell is on the top edge of the grid.
int is_top_edge(int y) {
  return y == 0;
}

// Check if a cell is on the bottom edge of the grid.
int is_bottom_edge(int y) {
  return y == GRID_SIZE - 1;
}

// Check if a cell is in the top-left corner of the grid.
int is_top_left_corner(int x, int y) {
  return is_left_edge(x) && is_top_edge(y);
}

// Check if a cell is in the top-right corner of the grid.
int is_top_right_corner(int x, int y) {
  return is_right_edge(x) && is_top_edge(y);
}

// Check if a cell is in the bottom-left corner of the grid.
int is_bottom_left_corner(int x, int y) {
  return is_left_edge(x) && is_bottom_edge(y);
}

// Check if a cell is in the bottom-right corner of the grid.
int is_bottom_right_corner(int x, int y) {
  return is_right_edge(x) && is_bottom_edge(y);
}

// Check if a cell is on the left edge and not in the top-left corner.
int is_left_edge_and_not_top_left_corner(int x, int y) {
  return is_left_edge(x) && !is_top_left_corner(x, y);
}

// Check if a cell is on the right edge and not in the top-right corner.
int is_right_edge_and_not_top_right_corner(int x, int y) {
  return is_right_edge(x) && !is_top_right_corner(x, y);
}

// Check if a cell is on the top edge and not in the top-left or top-right corner.
int is_top_edge_and_not_corner(int x, int y) {
  return is_top_edge(y) && !is_top_left_corner(x, y) && !is_top_right_corner(x, y);
}

// Check if a cell is on the bottom edge and not in the bottom-left or bottom-right corner.
int is_bottom_edge_and_not_corner(int x, int y) {
  return is_bottom_edge(y) && !is_bottom_left_corner(x, y) && !is_bottom_right_corner(x, y);
}

// Check if a cell has an open cell to its left.
int has_open_left(grid *g, int x, int y) {
  return is_open(g, x - 1, y);
}

// Check if a cell has an open cell to its right.
int has_open_right(grid *g, int x, int y) {
  return is_open(g, x + 1, y);
}

// Check if a cell has an open cell above it.
int has_open_above(grid *g, int x, int y) {
  return is_open(g, x, y - 1);
}

// Check if a cell has an open cell below it.
int has_open_below(grid *g, int x, int y) {
  return is_open(g, x, y + 1);
}

// Check if a cell is part of a percolating path.
int is_percolating(grid *g, int x, int y) {
  // If the cell is on the top edge, it is part of a percolating path if it is open.
  if (is_top_edge(y)) {
    return is_open(g, x, y);
  }

  // If the cell is not on the top edge, it is part of a percolating path if it is open and has an open cell above it.
  return is_open(g, x, y) && has_open_above(g, x, y);
}

// Print the grid to the console.
void print_grid(grid *g) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%c", is_open(g, i, j) ? 'O' : 'X');
    }
    printf("\n");
  }
}

// Main function.
int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Create a grid.
  grid g;
  init_grid(&g);

  // Open some cells randomly.
  for (int i = 0; i < GRID_SIZE * GRID_SIZE / 2; i++) {
    int x = rand() % GRID_SIZE;
    int y = rand() % GRID_SIZE;
    open_cell(&g, x, y);
  }

  // Print the grid.
  print_grid(&g);

  // Check if the grid percolates.
  int percolates = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    if (is_percolating(&g, i, GRID_SIZE - 1)) {
      percolates = 1;
      break;
    }
  }

  // Print whether or not the grid percolates.
  printf("Percolates: %d\n", percolates);

  return 0;
}