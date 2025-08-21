//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20

int grid[GRID_SIZE][GRID_SIZE];
int visited[GRID_SIZE][GRID_SIZE];

void initialize_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = 0;
      visited[i][j] = 0;
    }
  }
}

void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the grid
  initialize_grid();

  // Fill the grid with random values
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = rand() % 2;
    }
  }

  // Print the initial grid
  printf("Initial grid:\n");
  print_grid();

  // Perform percolation simulation
  int count = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    if (grid[i][0] == 1) {
      count++;
      dfs(i, 0);
    }
  }

  // Print the final grid
  printf("\nFinal grid:\n");
  print_grid();

  // Print the number of paths that percolate
  printf("\nNumber of paths that percolate: %d\n", count);

  return 0;
}

void dfs(int x, int y) {
  if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
    return;
  }

  if (visited[x][y] == 1) {
    return;
  }

  visited[x][y] = 1;

  if (grid[x][y] == 0) {
    return;
  }

  // Recursively visit neighbors
  dfs(x - 1, y);
  dfs(x + 1, y);
  dfs(x, y - 1);
  dfs(x, y + 1);
}