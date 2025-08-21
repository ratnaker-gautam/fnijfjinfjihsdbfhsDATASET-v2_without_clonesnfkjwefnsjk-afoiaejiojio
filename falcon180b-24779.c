//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define POROSITY 0.5
#define DROPS 1000

int grid[ROWS][COLS];
int num_drops = 0;

void init_grid() {
  srand(time(NULL));
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      grid[i][j] = (rand() % 2)? 1 : 0;
    }
  }
}

void draw_grid() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (grid[i][j] == 1) {
        printf("X");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

void percolate() {
  int x, y, nx, ny;
  for (int i = 0; i < num_drops; i++) {
    x = rand() % ROWS;
    y = rand() % COLS;
    if (grid[x][y] == 1) {
      nx = (x + 1) % ROWS;
      ny = (y + 1) % COLS;
      if (grid[nx][ny] == 0) {
        grid[x][y] = 0;
        grid[nx][ny] = 1;
        num_drops--;
      }
    }
  }
}

int main() {
  init_grid();
  draw_grid();

  for (int i = 0; i < DROPS; i++) {
    int x = rand() % ROWS;
    int y = rand() % COLS;
    if (grid[x][y] == 0) {
      grid[x][y] = 1;
      num_drops++;
    }
  }

  int connected = 0;
  while (connected < ROWS - 1 || connected < COLS - 1) {
    draw_grid();
    percolate();
    connected = 0;
    for (int i = 0; i < ROWS; i++) {
      for (int j = 0; j < COLS; j++) {
        if (grid[i][j] == 1) {
          connected++;
        }
      }
    }
  }

  printf("Connected: %d\n", connected);

  return 0;
}