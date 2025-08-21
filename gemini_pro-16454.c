//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: lively
#include <stdio.h>
#include <stdlib.h>

#define N 9

int grid[N][N];
int solved = 0;

int is_safe(int row, int col, int num) {
  for (int i = 0; i < N; i++) {
    if (grid[row][i] == num || grid[i][col] == num) {
      return 0;
    }
  }

  int box_row = row / 3;
  int box_col = col / 3;
  for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
    for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
      if (grid[i][j] == num) {
        return 0;
      }
    }
  }

  return 1;
}

void solve_sudoku() {
  for (int row = 0; row < N; row++) {
    for (int col = 0; col < N; col++) {
      if (grid[row][col] == 0) {
        for (int num = 1; num <= N; num++) {
          if (is_safe(row, col, num)) {
            grid[row][col] = num;
            solve_sudoku();
            if (solved) {
              return;
            }
            grid[row][col] = 0;
          }
        }
        return;
      }
    }
  }

  solved = 1;
}

void print_sudoku() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Puzzle from Wikipedia: https://en.wikipedia.org/wiki/Sudoku
  int puzzle[N][N] = {
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 6, 0},
    {8, 0, 0, 0, 6, 0, 0, 0, 3},
    {4, 0, 0, 8, 0, 3, 0, 0, 1},
    {7, 0, 0, 0, 2, 0, 0, 0, 6},
    {0, 6, 0, 0, 0, 0, 2, 8, 0},
    {0, 0, 0, 4, 1, 9, 0, 0, 5},
    {0, 0, 0, 0, 8, 0, 0, 7, 9}
  };

  // Copy the puzzle into the grid
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = puzzle[i][j];
    }
  }

  solve_sudoku();

  if (solved) {
    printf("Solved Sudoku:\n");
    print_sudoku();
  } else {
    printf("No solution found.\n");
  }

  return 0;
}