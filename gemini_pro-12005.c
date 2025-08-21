//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 20

int grid[ROWS][COLS];

void printGrid() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

void initGrid() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

int countNeighbors(int row, int col) {
  int count = 0;
  for (int i = row - 1; i <= row + 1; i++) {
    for (int j = col - 1; j <= col + 1; j++) {
      if (i >= 0 && i < ROWS && j >= 0 && j < COLS && (i != row || j != col) && grid[i][j] == 1) {
        count++;
      }
    }
  }
  return count;
}

void updateGrid() {
  int newGrid[ROWS][COLS];
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      int neighbors = countNeighbors(i, j);
      if (grid[i][j] == 1) {
        if (neighbors == 2 || neighbors == 3) {
          newGrid[i][j] = 1;
        } else {
          newGrid[i][j] = 0;
        }
      } else {
        if (neighbors == 3) {
          newGrid[i][j] = 1;
        } else {
          newGrid[i][j] = 0;
        }
      }
    }
  }
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      grid[i][j] = newGrid[i][j];
    }
  }
}

int main() {
  srand(time(NULL));
  initGrid();

  while (1) {
    printGrid();
    updateGrid();
    sleep(1);
    system("clear");
  }

  return 0;
}