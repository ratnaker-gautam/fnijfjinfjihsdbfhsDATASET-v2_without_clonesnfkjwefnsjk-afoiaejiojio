//GEMINI-pro DATASET v1.0 Category: Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define ALIVE 'X'
#define DEAD ' '

char grid[HEIGHT][WIDTH];

void init_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = rand() % 2 ? ALIVE : DEAD;
    }
  }
}

void print_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) continue;
      if (x + i >= 0 && x + i < HEIGHT && y + j >= 0 && y + j < WIDTH &&
          grid[x + i][y + j] == ALIVE) {
        count++;
      }
    }
  }
  return count;
}

void update_grid() {
  char new_grid[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = count_neighbors(i, j);
      if (grid[i][j] == ALIVE) {
        if (neighbors == 2 || neighbors == 3) {
          new_grid[i][j] = ALIVE;
        } else {
          new_grid[i][j] = DEAD;
        }
      } else {
        if (neighbors == 3) {
          new_grid[i][j] = ALIVE;
        } else {
          new_grid[i][j] = DEAD;
        }
      }
    }
  }
  memcpy(grid, new_grid, sizeof(grid));
}

int main() {
  srand(time(NULL));
  init_grid();
  while (1) {
    print_grid();
    update_grid();
    sleep(1);
  }
  return 0;
}