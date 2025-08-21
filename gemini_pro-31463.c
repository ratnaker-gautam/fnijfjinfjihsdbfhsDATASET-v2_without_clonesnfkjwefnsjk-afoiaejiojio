//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

int is_valid(int row, int col, int num) {
  // Check row
  for (int i = 0; i < N; i++) {
    if (grid[row][i] == num) {
      return 0;
    }
  }
  // Check column
  for (int i = 0; i < N; i++) {
    if (grid[i][col] == num) {
      return 0;
    }
  }
  // Check box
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
  // Loop through all empty cells
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (grid[i][j] == 0) {
        // Try all possible numbers
        for (int num = 1; num <= N; num++) {
          if (is_valid(i, j, num)) {
            // Set the cell to the number
            grid[i][j] = num;
            // Solve the rest of the grid
            solve_sudoku();
            // If the grid is solved, return
            if (solved) {
              return;
            }
            // If the grid is not solved, reset the cell to 0
            grid[i][j] = 0;
          }
        }
        // If no possible numbers are found, return
        return;
      }
    }
  }
  // If all cells are filled, the grid is solved
  solved = 1;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random Sudoku grid
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = rand() % N + 1;
    }
  }

  // Print the grid
  printf("Unsolved Sudoku grid:\n");
  print_grid();

  // Solve the grid
  solve_sudoku();

  // Print the solved grid
  printf("Solved Sudoku grid:\n");
  print_grid();

  return 0;
}