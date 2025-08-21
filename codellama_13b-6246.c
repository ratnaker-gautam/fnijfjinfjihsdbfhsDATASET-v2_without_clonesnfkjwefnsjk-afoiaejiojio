//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define CELLS (WIDTH * HEIGHT)
#define STEPS 100

typedef struct {
  int x, y;
} Cell;

void init_grid(Cell grid[CELLS]) {
  for (int i = 0; i < CELLS; i++) {
    grid[i].x = i % WIDTH;
    grid[i].y = i / WIDTH;
  }
}

void print_grid(Cell grid[CELLS]) {
  for (int i = 0; i < CELLS; i++) {
    printf(" %c ", grid[i].x == 0 ? '|' : ' ');
    printf("%c", grid[i].y == 0 ? ' ' : '_');
    if (grid[i].x == WIDTH - 1) printf("|\n");
  }
}

int count_neighbors(Cell grid[CELLS], int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      int xx = x + i;
      int yy = y + j;
      if (xx >= 0 && xx < WIDTH && yy >= 0 && yy < HEIGHT) {
        if (grid[xx + yy * WIDTH].x == 1) count++;
      }
    }
  }
  return count;
}

void update_grid(Cell grid[CELLS]) {
  Cell new_grid[CELLS];
  for (int i = 0; i < CELLS; i++) {
    int x = grid[i].x;
    int y = grid[i].y;
    int neighbors = count_neighbors(grid, x, y);
    if (grid[i].x == 1) {
      if (neighbors < 2 || neighbors > 3) new_grid[i].x = 0;
      else new_grid[i].x = 1;
    } else {
      if (neighbors == 3) new_grid[i].x = 1;
      else new_grid[i].x = 0;
    }
  }
  memcpy(grid, new_grid, sizeof(Cell) * CELLS);
}

int main() {
  srand(time(NULL));
  Cell grid[CELLS];
  init_grid(grid);
  for (int i = 0; i < STEPS; i++) {
    print_grid(grid);
    update_grid(grid);
    printf("\n");
  }
  return 0;
}