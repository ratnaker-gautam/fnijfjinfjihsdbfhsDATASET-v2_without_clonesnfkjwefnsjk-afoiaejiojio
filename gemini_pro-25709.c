//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

int world[HEIGHT][WIDTH];
int nextWorld[HEIGHT][WIDTH];

void initWorld() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      world[y][x] = rand() % 2;
    }
  }
}

void printWorld() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", world[y][x] ? '#' : ' ');
    }
    printf("\n");
  }
}

int countNeighbors(int x, int y) {
  int count = 0;
  for (int i = y - 1; i <= y + 1; i++) {
    for (int j = x - 1; j <= x + 1; j++) {
      if (i < 0 || i >= HEIGHT || j < 0 || j >= WIDTH) continue;
      if (world[i][j]) count++;
    }
  }
  return count;
}

void updateWorld() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      int neighbors = countNeighbors(x, y);
      if (world[y][x]) {
        nextWorld[y][x] = (neighbors == 2 || neighbors == 3);
      } else {
        nextWorld[y][x] = (neighbors == 3);
      }
    }
  }
  memcpy(world, nextWorld, sizeof(world));
}

int main() {
  srand(time(NULL));
  initWorld();
  while (1) {
    printWorld();
    updateWorld();
    getchar();  // pause
  }
  return 0;
}