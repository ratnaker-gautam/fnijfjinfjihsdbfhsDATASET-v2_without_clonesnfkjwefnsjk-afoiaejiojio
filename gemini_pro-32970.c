//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// grid dimensions
#define GRID_WIDTH 10
#define GRID_HEIGHT 10

// probability of a cell being open
#define OPEN_PROBABILITY 0.5

// union-find data structure
int id[GRID_WIDTH * GRID_HEIGHT];

// initialize the union-find data structure
void init_union_find() {
  for (int i = 0; i < GRID_WIDTH * GRID_HEIGHT; i++) {
    id[i] = i;
  }
}

// find the root of the tree containing p
int find(int p) {
  while (p != id[p]) {
    p = id[p];
  }
  return p;
}

// unite the trees containing p and q
void unite(int p, int q) {
  int root_p = find(p);
  int root_q = find(q);
  id[root_p] = root_q;
}

// generate a random grid of open and closed cells
void generate_grid(int grid[GRID_WIDTH][GRID_HEIGHT]) {
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      grid[i][j] = (rand() % 100) < OPEN_PROBABILITY * 100;
    }
  }
}

// print the grid to the console
void print_grid(int grid[GRID_WIDTH][GRID_HEIGHT]) {
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      printf("%c", grid[i][j] ? 'O' : 'X');
    }
    printf("\n");
  }
}

// check if the grid percolates
int percolates(int grid[GRID_WIDTH][GRID_HEIGHT]) {
  // initialize the union-find data structure
  init_union_find();

  // iterate over the grid
  for (int i = 0; i < GRID_WIDTH; i++) {
    for (int j = 0; j < GRID_HEIGHT; j++) {
      // if the cell is open
      if (grid[i][j]) {
        // unite the cell with its neighbors
        if (i > 0 && grid[i - 1][j]) {
          unite(i * GRID_WIDTH + j, (i - 1) * GRID_WIDTH + j);
        }
        if (i < GRID_WIDTH - 1 && grid[i + 1][j]) {
          unite(i * GRID_WIDTH + j, (i + 1) * GRID_WIDTH + j);
        }
        if (j > 0 && grid[i][j - 1]) {
          unite(i * GRID_WIDTH + j, i * GRID_WIDTH + j - 1);
        }
        if (j < GRID_HEIGHT - 1 && grid[i][j + 1]) {
          unite(i * GRID_WIDTH + j, i * GRID_WIDTH + j + 1);
        }
      }
    }
  }

  // check if the top and bottom rows are connected
  for (int i = 0; i < GRID_WIDTH; i++) {
    if (find(i) == find(GRID_WIDTH * GRID_HEIGHT - 1)) {
      return 1;
    }
  }

  return 0;
}

int main() {
  // seed the random number generator
  srand(time(NULL));

  // generate a random grid
  int grid[GRID_WIDTH][GRID_HEIGHT];
  generate_grid(grid);

  // print the grid to the console
  print_grid(grid);

  // check if the grid percolates
  int does_percolate = percolates(grid);

  // print the result to the console
  printf("The grid %s percolate.\n", does_percolate ? "does" : "does not");

  return 0;
}