//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int grid[HEIGHT][WIDTH];

void initGrid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = 0;
    }
  }
}

void displayGrid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j] ? 'O' : ' ');
    }
    printf("\n");
  }
}

int countNeighbors(int x, int y) {
  int count = 0;
  for (int i = x - 1; i <= x + 1; i++) {
    for (int j = y - 1; j <= y + 1; j++) {
      if (i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH && !(i == x && j == y) && grid[i][j]) {
        count++;
      }
    }
  }
  return count;
}

void updateGrid() {
  int newGrid[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int neighbors = countNeighbors(i, j);
      if (grid[i][j]) {
        newGrid[i][j] = neighbors == 2 || neighbors == 3;
      } else {
        newGrid[i][j] = neighbors == 3;
      }
    }
  }
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = newGrid[i][j];
    }
  }
}

int main() {
  srand(time(NULL));

  initGrid();

  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = rand() % 2;
    }
  }

  while (1) {
    displayGrid();
    printf("\n");
    updateGrid();
    sleep(1);
  }

  return 0;
}