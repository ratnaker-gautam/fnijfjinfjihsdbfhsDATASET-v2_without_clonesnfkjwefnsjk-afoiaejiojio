//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define constants
#define ROWS 10
#define COLS 10
#define POROSITY 0.7

// Define data structures
typedef struct {
  int row;
  int col;
} Cell;

Cell grid[ROWS][COLS];

int main() {
  srand(time(NULL));

  // Initialize grid
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      grid[i][j].row = i;
      grid[i][j].col = j;
    }
  }

  // Create percolation path
  int startRow = rand() % ROWS;
  int startCol = rand() % COLS;
  grid[startRow][startCol].row = -1;

  int endRow = rand() % ROWS;
  int endCol = rand() % COLS;
  grid[endRow][endCol].row = -1;

  // Percolate
  int numFlows = 0;
  while (numFlows < 1000) {
    int row = rand() % ROWS;
    int col = rand() % COLS;

    if (grid[row][col].row == -1) {
      continue;
    }

    int flowRow = row;
    int flowCol = col;

    while (grid[flowRow][flowCol].row!= -1 && flowRow < ROWS - 1 && flowCol < COLS - 1) {
      flowRow++;
      flowCol++;
    }

    if (grid[flowRow][flowCol].row == -1) {
      grid[row][col].row = -1;
      numFlows++;
    }
  }

  // Print grid
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (grid[i][j].row == -1) {
        printf("-");
      } else {
        printf("%d", grid[i][j].row);
      }
    }
    printf("\n");
  }

  return 0;
}