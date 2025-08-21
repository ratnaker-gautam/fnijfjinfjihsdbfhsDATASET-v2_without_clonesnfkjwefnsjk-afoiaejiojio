//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid size
#define N 10

// Probability of a cell being open
#define P 0.5

// Data structure to represent a cell
typedef struct cell {
  int open; // 0 if closed, 1 if open
  int visited; // 0 if unvisited, 1 if visited
} cell;

// Data structure to represent the grid
typedef struct grid {
  cell cells[N][N];
} grid;

// Function to initialize the grid
void init_grid(grid *g) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      g->cells[i][j].open = (rand() < RAND_MAX * P);
      g->cells[i][j].visited = 0;
    }
  }
}

// Function to print the grid
void print_grid(grid *g) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", g->cells[i][j].open);
    }
    printf("\n");
  }
}

// Function to check if a cell is open
int is_open(grid *g, int x, int y) {
  return g->cells[x][y].open;
}

// Function to check if a cell has been visited
int is_visited(grid *g, int x, int y) {
  return g->cells[x][y].visited;
}

// Function to set a cell to visited
void set_visited(grid *g, int x, int y) {
  g->cells[x][y].visited = 1;
}

// Function to check if a cell is on the edge of the grid
int is_edge(int x, int y) {
  return x == 0 || x == N - 1 || y == 0 || y == N - 1;
}

// Function to check if a cell is part of a cluster that reaches the edge of the grid
int is_percolating(grid *g, int x, int y) {
  if (!is_open(g, x, y)) {
    return 0;
  }
  if (is_edge(x, y)) {
    return 1;
  }
  if (is_visited(g, x, y)) {
    return 0;
  }
  set_visited(g, x, y);
  return is_percolating(g, x - 1, y) || is_percolating(g, x + 1, y) || is_percolating(g, x, y - 1) || is_percolating(g, x, y + 1);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create the grid
  grid g;

  // Initialize the grid
  init_grid(&g);

  // Print the grid
  print_grid(&g);

  // Check if the grid percolates
  int percolates = is_percolating(&g, N / 2, N / 2);

  // Print the result
  printf("The grid %s percolate.\n", percolates ? "does" : "does not");

  return 0;
}