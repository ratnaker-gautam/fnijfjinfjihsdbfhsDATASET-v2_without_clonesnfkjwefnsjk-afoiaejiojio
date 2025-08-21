//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GRID_SIZE 20
#define PROBABILITY 0.5
#define EMPTY ' '
#define OCCUPIED '#'

char grid[GRID_SIZE][GRID_SIZE];

void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = EMPTY;
    }
  }
}

void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%c", grid[i][j]);
    }
    putchar('\n');
  }
}

void fill_grid_randomly() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = (rand() < (RAND_MAX * PROBABILITY)) ? OCCUPIED : EMPTY;
    }
  }
}

int count_connected_components() {
  int n = 0;
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (grid[i][j] == OCCUPIED) {
        if ((i == 0 || grid[i - 1][j] == EMPTY) &&
            (j == 0 || grid[i][j - 1] == EMPTY)) {
          n++;
        }
      }
    }
  }
  return n;
}

int main() {
  srand(time(NULL));
  init_grid();
  fill_grid_randomly();
  print_grid();
  printf("Number of connected components: %d\n", count_connected_components());
  return 0;
}