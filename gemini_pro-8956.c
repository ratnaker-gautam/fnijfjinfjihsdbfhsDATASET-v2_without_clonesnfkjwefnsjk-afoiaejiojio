//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define MAX_PERCOLATION 5

int grid[ROWS][COLS];
int count = 0;

void init_grid() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      grid[i][j] = 0;
    }
  }
}

void print_grid() {
  printf("Grid:\n");
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

void which_row(int i)
{
  int k;
  for (k = 0; k < COLS; k++)
  {
    if (grid[i][k] == 1)
      return;
  }

  for (k = 0; k < COLS; k++)
    grid[i][k] = 1;
}

void calculate_score() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (grid[i][j] == 1) {
        count++;
      }
    }
  }
  if (count >= MAX_PERCOLATION) {
    printf("Percolation threshold reached: %d\n", count);
  } else {
    printf("Percolation threshold not reached: %d\n", count);
  }
}

void clear_grid() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      grid[i][j] = 0;
    }
  }
  count = 0;
}

int main() {
  srand(time(NULL));
  init_grid();

  for (int i = 0; i < ROWS; i++) {
    which_row(i);
  }

  print_grid();
  calculate_score();
  clear_grid();

  return 0;
}