//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 40
#define CELLS (WIDTH * HEIGHT)

typedef struct {
  int x;
  int y;
} Cell;

void print_grid(Cell grid[CELLS]) {
  int i;
  for (i = 0; i < CELLS; i++) {
    if (grid[i].x == 0 && grid[i].y == 0) {
      printf("*");
    } else {
      printf(" ");
    }
    if (i % WIDTH == 0) {
      printf("\n");
    }
  }
}

void update_grid(Cell grid[CELLS]) {
  int i;
  for (i = 0; i < CELLS; i++) {
    int neighbors = 0;
    if (grid[i].x > 0) {
      if (grid[i - 1].y == grid[i].y) {
        neighbors++;
      }
      if (grid[i - WIDTH].y == grid[i].y) {
        neighbors++;
      }
      if (grid[i - 1 - WIDTH].y == grid[i].y) {
        neighbors++;
      }
    }
    if (grid[i].x < WIDTH - 1) {
      if (grid[i + 1].y == grid[i].y) {
        neighbors++;
      }
      if (grid[i + WIDTH].y == grid[i].y) {
        neighbors++;
      }
      if (grid[i + 1 + WIDTH].y == grid[i].y) {
        neighbors++;
      }
    }
    if (grid[i].y > 0) {
      if (grid[i - WIDTH].x == grid[i].x) {
        neighbors++;
      }
      if (grid[i - 1 - WIDTH].x == grid[i].x) {
        neighbors++;
      }
      if (grid[i - WIDTH - 1].x == grid[i].x) {
        neighbors++;
      }
    }
    if (grid[i].y < HEIGHT - 1) {
      if (grid[i + WIDTH].x == grid[i].x) {
        neighbors++;
      }
      if (grid[i + 1 + WIDTH].x == grid[i].x) {
        neighbors++;
      }
      if (grid[i + WIDTH + 1].x == grid[i].x) {
        neighbors++;
      }
    }
    if (neighbors < 2 || neighbors > 3) {
      grid[i].x = 0;
      grid[i].y = 0;
    }
  }
}

int main() {
  srand(time(NULL));

  Cell grid[CELLS];
  int i;
  for (i = 0; i < CELLS; i++) {
    grid[i].x = 0;
    grid[i].y = 0;
  }
  grid[rand() % CELLS].x = 1;
  grid[rand() % CELLS].y = 1;

  while (1) {
    print_grid(grid);
    update_grid(grid);
    sleep(1);
  }

  return 0;
}