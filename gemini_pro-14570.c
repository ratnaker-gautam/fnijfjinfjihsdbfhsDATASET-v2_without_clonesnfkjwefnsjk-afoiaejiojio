//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

char grid[HEIGHT][WIDTH];
char nextGrid[HEIGHT][WIDTH];

void initGrid() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      grid[y][x] = (rand() % 2 == 0) ? '.' : '*';
    }
  }
}

void printGrid() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", grid[y][x]);
    }
    printf("\n");
  }
}

int countNeighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }
      if (x + i >= 0 && x + i < WIDTH && y + j >= 0 && y + j < HEIGHT) {
        count += (grid[y + j][x + i] == '*');
      }
    }
  }
  return count;
}

void updateGrid() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      int neighbors = countNeighbors(x, y);
      if (grid[y][x] == '*') {
        if (neighbors < 2 || neighbors > 3) {
          nextGrid[y][x] = '.';
        } else {
          nextGrid[y][x] = '*';
        }
      } else {
        if (neighbors == 3) {
          nextGrid[y][x] = '*';
        } else {
          nextGrid[y][x] = '.';
        }
      }
    }
  }
  memcpy(grid, nextGrid, sizeof(grid));
}

int main() {
  initGrid();

  while (1) {
    printGrid();
    updateGrid();
    usleep(100000);
  }

  return 0;
}