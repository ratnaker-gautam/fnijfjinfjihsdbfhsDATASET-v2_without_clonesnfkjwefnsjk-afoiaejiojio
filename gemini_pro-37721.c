//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DIM 10

typedef struct {
  int open;
  int full;
} site_t;

site_t grid[DIM][DIM];

int main() {
  srand(time(NULL));

  // Open sites randomly
  for (int i = 0; i < DIM; i++) {
    for (int j = 0; j < DIM; j++) {
      grid[i][j].open = rand() % 2;
      grid[i][j].full = 0;
    }
  }

  // Percolate
  for (int i = 0; i < DIM; i++) {
    if (grid[i][0].open) {
      grid[i][0].full = 1;
      percolate(i, 0);
    }
  }

  // Check if percolated
  int percolated = 0;
  for (int i = 0; i < DIM; i++) {
    if (grid[i][DIM - 1].full) {
      percolated = 1;
      break;
    }
  }

  // Print grid
  for (int i = 0; i < DIM; i++) {
    for (int j = 0; j < DIM; j++) {
      printf("%d ", grid[i][j].full);
    }
    printf("\n");
  }

  if (percolated) {
    printf("Percolated\n");
  } else {
    printf("Not percolated\n");
  }

  return 0;
}

void percolate(int i, int j) {
  if (i < 0 || i >= DIM || j < 0 || j >= DIM) {
    return;
  }

  if (!grid[i][j].open) {
    return;
  }

  if (grid[i][j].full) {
    return;
  }

  grid[i][j].full = 1;

  percolate(i - 1, j);
  percolate(i + 1, j);
  percolate(i, j - 1);
  percolate(i, j + 1);
}