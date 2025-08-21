//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  int grid[HEIGHT][WIDTH];
  int nextGrid[HEIGHT][WIDTH];

  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      grid[y][x] = rand() % 2;
    }
  }

  while (1) {
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        int neighbors = 0;

        for (int dy = -1; dy <= 1; dy++) {
          for (int dx = -1; dx <= 1; dx++) {
            if (dy == 0 && dx == 0) {
              continue;
            }

            int nx = x + dx;
            int ny = y + dy;

            if (nx < 0) {
              nx = WIDTH - 1;
            } else if (nx >= WIDTH) {
              nx = 0;
            }

            if (ny < 0) {
              ny = HEIGHT - 1;
            } else if (ny >= HEIGHT) {
              ny = 0;
            }

            neighbors += grid[ny][nx];
          }
        }

        if (grid[y][x] && neighbors < 2) {
          nextGrid[y][x] = 0;
        } else if (grid[y][x] && neighbors > 3) {
          nextGrid[y][x] = 0;
        } else if (!grid[y][x] && neighbors == 3) {
          nextGrid[y][x] = 1;
        } else {
          nextGrid[y][x] = grid[y][x];
        }
      }
    }

    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        grid[y][x] = nextGrid[y][x];
      }
    }

    system("clear");

    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        putchar(grid[y][x] ? '#' : '.');
      }
      putchar('\n');
    }
  }

  return 0;
}