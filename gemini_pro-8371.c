//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50

int world[ROWS][COLS];  // current game of life world
int nextWorld[ROWS][COLS]; // next game of life world

void initWorld() {
  int i, j;
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      world[i][j] = rand() % 2;
    }
  }
}

void printWorld() {
  int i, j;
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      printf("%d", world[i][j]);
    }
    printf("\n");
  }
}

int countNeighbors(int r, int c) {
  int count = 0;
  for (int i = r - 1; i <= r + 1; i++) {
    for (int j = c - 1; j <= c + 1; j++) {
      if (i >= 0 && i < ROWS && j >= 0 && j < COLS && !(i == r && j == c) &&
          world[i][j]) {
        count++;
      }
    }
  }
  return count;
}

void updateWorld() {
  int i, j;
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      int neighbors = countNeighbors(i, j);
      if (world[i][j]) {
        if (neighbors == 2 || neighbors == 3) {
          nextWorld[i][j] = 1;
        } else {
          nextWorld[i][j] = 0;
        }
      } else {
        if (neighbors == 3) {
          nextWorld[i][j] = 1;
        } else {
          nextWorld[i][j] = 0;
        }
      }
    }
  }
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      world[i][j] = nextWorld[i][j];
    }
  }
}

int main() {
  srand(time(NULL));
  initWorld();
  printWorld();
  while (1) {
    updateWorld();
    printWorld();
    getchar();
  }
  return 0;
}