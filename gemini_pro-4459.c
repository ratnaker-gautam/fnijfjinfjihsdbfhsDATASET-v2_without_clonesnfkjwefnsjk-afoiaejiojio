//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

#define ALIVE 'X'
#define DEAD ' '

char grid[HEIGHT][WIDTH];

void initGrid() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      grid[y][x] = (rand() % 2) ? ALIVE : DEAD;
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
  for (int dy = -1; dy <= 1; dy++) {
    for (int dx = -1; dx <= 1; dx++) {
      if (dx == 0 && dy == 0) continue;
      int nx = (x + dx + WIDTH) % WIDTH;
      int ny = (y + dy + HEIGHT) % HEIGHT;
      if (grid[ny][nx] == ALIVE) count++;
    }
  }
  return count;
}

void updateGrid() {
  char newGrid[HEIGHT][WIDTH];
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      int neighbors = countNeighbors(x, y);
      if (grid[y][x] == ALIVE) {
        newGrid[y][x] = (neighbors == 2 || neighbors == 3) ? ALIVE : DEAD;
      } else {
        newGrid[y][x] = (neighbors == 3) ? ALIVE : DEAD;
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
    sleep(1);
  }
  return 0;
}