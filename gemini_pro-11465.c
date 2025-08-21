//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 9

int grid[N][N];
int solved[N][N];

int main() {
  srand(time(NULL));

  // Generate a random sudoku puzzle
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = rand() % N + 1;
    }
  }

  // Solve the sudoku puzzle
  if (solve(0, 0)) {
    // Print the solved puzzle
    for (int i = 0; i < N; i++) {
      for (int j = 0; j < N; j++) {
        printf("%d ", solved[i][j]);
      }
      printf("\n");
    }
  } else {
    printf("No solution found.\n");
  }

  return 0;
}

int solve(int row, int col) {
  if (row == N - 1 && col == N) {
    // The puzzle is solved
    return 1;
  }

  // Check if the current cell is already filled
  if (grid[row][col] != 0) {
    // Skip to the next cell
    return solve(row + (col + 1) / N, (col + 1) % N);
  }

  // Try all possible values for the current cell
  for (int i = 1; i <= N; i++) {
    // Check if the value is valid
    if (is_valid(row, col, i)) {
      // Set the value and solve the rest of the puzzle
      solved[row][col] = i;
      if (solve(row + (col + 1) / N, (col + 1) % N)) {
        return 1;
      }
      // Reset the value if the rest of the puzzle could not be solved
      solved[row][col] = 0;
    }
  }

  // No solution found
  return 0;
}

int is_valid(int row, int col, int value) {
  // Check if the value is already present in the row
  for (int i = 0; i < N; i++) {
    if (grid[row][i] == value) {
      return 0;
    }
  }

  // Check if the value is already present in the column
  for (int i = 0; i < N; i++) {
    if (grid[i][col] == value) {
      return 0;
    }
  }

  // Check if the value is already present in the 3x3 subgrid
  int start_row = row - row % 3;
  int start_col = col - col % 3;
  for (int i = start_row; i < start_row + 3; i++) {
    for (int j = start_col; j < start_col + 3; j++) {
      if (grid[i][j] == value) {
        return 0;
      }
    }
  }

  // The value is valid
  return 1;
}