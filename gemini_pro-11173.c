//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define N 9

int grid[N][N];
int solved = 0;

void print_grid() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

int is_safe(int row, int col, int num) {
  for (int i = 0; i < N; i++) {
    if (grid[row][i] == num) {
      return 0;
    }
  }
  for (int j = 0; j < N; j++) {
    if (grid[j][col] == num) {
      return 0;
    }
  }
  int box_row = (row / 3) * 3;
  int box_col = (col / 3) * 3;
  for (int i = box_row; i < box_row + 3; i++) {
    for (int j = box_col; j < box_col + 3; j++) {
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

int main() {
  // Initialize the grid with the puzzle to be solved.
  grid[0][0] = 5; grid[0][1] = 3; grid[0][2] = 0; grid[0][3] = 0; grid[0][4] = 7; grid[0][5] = 0; grid[0][6] = 0; grid[0][7] = 0; grid[0][8] = 0;
  grid[1][0] = 6; grid[1][1] = 0; grid[1][2] = 0; grid[1][3] = 1; grid[1][4] = 9; grid[1][5] = 5; grid[1][6] = 0; grid[1][7] = 0; grid[1][8] = 0;
  grid[2][0] = 0; grid[2][1] = 9; grid[2][2] = 8; grid[2][3] = 0; grid[2][4] = 0; grid[2][5] = 0; grid[2][6] = 0; grid[2][7] = 6; grid[2][8] = 0;
  grid[3][0] = 8; grid[3][1] = 0; grid[3][2] = 0; grid[3][3] = 0; grid[3][4] = 6; grid[3][5] = 0; grid[3][6] = 0; grid[3][7] = 0; grid[3][8] = 3;
  grid[4][0] = 4; grid[4][1] = 0; grid[4][2] = 0; grid[4][3] = 8; grid[4][4] = 0; grid[4][5] = 3; grid[4][6] = 0; grid[4][7] = 0; grid[4][8] = 1;
  grid[5][0] = 7; grid[5][1] = 0; grid[5][2] = 0; grid[5][3] = 0; grid[5][4] = 2; grid[5][5] = 0; grid[5][6] = 0; grid[5][7] = 0; grid[5][8] = 6;
  grid[6][0] = 0; grid[6][1] = 6; grid[6][2] = 0; grid[6][3] = 0; grid[6][4] = 0; grid[6][5] = 0; grid[6][6] = 2; grid[6][7] = 8; grid[6][8] = 0;
  grid[7][0] = 0; grid[7][1] = 0; grid[7][2] = 0; grid[7][3] = 4; grid[7][4] = 1; grid[7][5] = 9; grid[7][6] = 0; grid[7][7] = 0; grid[7][8] = 5;
  grid[8][0] = 0; grid[8][1] = 0; grid[8][2] = 0; grid[8][3] = 0; grid[8][4] = 8; grid[8][5] = 0; grid[8][6] = 0; grid[8][7] = 7; grid[8][8] = 9;

  // Print the initial grid.
  printf("Initial grid:\n");
  print_grid();

  // Solve the Sudoku puzzle.
  solve_sudoku();

  // Print the solved grid.
  printf("Solved grid:\n");
  print_grid();

  return 0;
}