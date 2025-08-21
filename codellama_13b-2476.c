//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
  int x;
  int y;
  int alive;
} Cell;

Cell grid[WIDTH][HEIGHT];

void init_grid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j].x = i;
      grid[i][j].y = j;
      grid[i][j].alive = 0;
    }
  }
}

void print_grid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (grid[i][j].alive) {
        printf("x");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

void update_grid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      int neighbors = 0;
      for (int k = -1; k < 2; k++) {
        for (int l = -1; l < 2; l++) {
          if (grid[i + k][j + l].alive) {
            neighbors++;
          }
        }
      }
      if (neighbors == 3) {
        grid[i][j].alive = 1;
      } else if (neighbors < 2) {
        grid[i][j].alive = 0;
      } else if (neighbors > 3) {
        grid[i][j].alive = 0;
      }
    }
  }
}

int main() {
  srand(time(NULL));
  init_grid();
  for (int i = 0; i < 10; i++) {
    update_grid();
    print_grid();
    printf("\n");
    sleep(1);
  }
  return 0;
}