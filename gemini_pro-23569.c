//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100
#define P_THRESHOLD 0.5

int grid[GRID_SIZE][GRID_SIZE];
int open_sites;

void init_grid() {
  srand(time(NULL));
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = rand() % 2;
      open_sites += grid[i][j];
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

int count_open_sites() {
  int count = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (grid[i][j]) {
        count++;
      }
    }
  }
  return count;
}

int main() {
  init_grid();
  print_grid();

  int open_sites_count = count_open_sites();
  double p = (double)open_sites_count / (GRID_SIZE * GRID_SIZE);

  printf("Initial open sites: %d\n", open_sites_count);
  printf("p: %.2f\n", p);

  if (p >= P_THRESHOLD) {
    printf("Percolation occurs!\n");
  } else {
    printf("Percolation does not occur.\n");
  }

  return 0;
}