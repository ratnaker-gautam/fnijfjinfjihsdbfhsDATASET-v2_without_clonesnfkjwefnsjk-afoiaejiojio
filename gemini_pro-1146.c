//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 50

int grid[HEIGHT][WIDTH];

void initGrid() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      grid[y][x] = rand() % 2;
    }
  }
}

void printGrid() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", grid[y][x] ? '#' : ' ');
    }
    printf("\n");
  }
}

int countNeighbors(int x, int y) {
  int count = 0;
  for (int i = y - 1; i <= y + 1; i++) {
    for (int j = x - 1; j <= x + 1; j++) {
      if (i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH && !(i == y && j == x) &&
          grid[i][j]) {
        count++;
      }
    }
  }
  return count;
}

void updateGrid() {
  int newGrid[HEIGHT][WIDTH];
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      int neighbors = countNeighbors(x, y);
      if (grid[y][x]) {
        newGrid[y][x] = neighbors == 2 || neighbors == 3;
      } else {
        newGrid[y][x] = neighbors == 3;
      }
    }
  }
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      grid[y][x] = newGrid[y][x];
    }
  }
}

int main() {
  srand(time(NULL));
  initGrid();
  printGrid();
  while (1) {
    updateGrid();
    printGrid();
    usleep(100000);
  }
  return 0;
}