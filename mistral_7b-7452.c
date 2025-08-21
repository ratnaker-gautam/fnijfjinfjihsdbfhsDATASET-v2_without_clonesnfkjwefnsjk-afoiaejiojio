//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: Cryptic
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

typedef struct { int val; bool isSolved; } Cell;

bool isValid(int x, int y, int val, Cell grid[9][9]) {
  for (int i = 0; i < 9; i++)
    if (grid[x][i].val == val || grid[i][y].val == val)
      return false;
  int boxX = x - x % 3, boxY = y - y % 3;
  for (int i = boxX; i < boxX + 3; i++)
    for (int j = boxY; j < boxY + 3; j++)
      if (grid[i][j].val == val)
        return false;
  return true;
}

bool solve(Cell grid[9][9], int x, int y, int val) {
  if (x > 8 || y > 8)
    return true;
  if (grid[x][y].isSolved)
    return solve(grid, x, y + 1, val + 1);
  for (int n = 1; n <= 9; n++) {
    if (isValid(x, y, n, grid)) {
      grid[x][y].val = n;
      if (solve(grid, x, y + 1, val + 1))
        return true;
      grid[x][y].val = 0;
    }
  }
  return false;
}

int main(void) {
  srand(time(NULL));
  Cell grid[9][9];
  for (int x = 0; x < 9; x++)
    for (int y = 0; y < 9; y++) {
      grid[x][y].isSolved = false;
      if (rand() % 10 > 5)
        grid[x][y].val = rand() % 10 + 1;
    }
  if (solve(grid, 0, 0, 1)) {
    for (int x = 0; x < 9; x++) {
      for (int y = 0; y < 9; y++) {
        printf("%d ", grid[x][y].val);
        if (y % 3 == 2 && y < 8)
          printf("| ");
        if (x % 3 == 2 && x < 8)
          printf("\n");
      }
    }
  } else {
    printf("Error: Could not solve Sudoku.\n");
  }
  return 0;
}