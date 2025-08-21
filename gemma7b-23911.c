//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 9

int main() {
  system("clear");
  srand(time(NULL));
  int grid[MAX][MAX] = {{0}};

  // Generate the Sudoku puzzle
  for (int i = 0; i < MAX; i++) {
    for (int j = 0; j < MAX; j++) {
      grid[i][j] = rand() % 9 + 1;
    }
  }

  // Print the puzzle
  printf("Here is your Sudoku puzzle:\n");
  for (int i = 0; i < MAX; i++) {
    for (int j = 0; j < MAX; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }

  // Solve the sudoku
  solveSudoku(grid);

  // Print the solution
  printf("Here is the solution to your sudoku puzzle:\n");
  for (int i = 0; i < MAX; i++) {
    for (int j = 0; j < MAX; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }

  return 0;
}

void solveSudoku(int **grid) {
  // Check if the Sudoku is solved
  if (isSudokuSolved(grid)) {
    return;
  }

  // Iterate over the grid
  for (int i = 0; i < MAX; i++) {
    for (int j = 0; j < MAX; j++) {
      // If the cell is blank, try to place a number there
      if (grid[i][j] == 0) {
        // Iterate over the possible numbers
        for (int n = 1; n <= MAX; n++) {
          // If the number is valid, place it in the cell
          if (isValid(grid, i, j, n)) {
            grid[i][j] = n;
            // Recursively solve the Sudoku
            solveSudoku(grid);
            // If the Sudoku is solved, return the solution
            if (isSudokuSolved(grid)) {
              return;
            }
            // If the Sudoku is not solved, reset the cell to 0
            grid[i][j] = 0;
          }
        }
      }
    }
  }

  // If the Sudoku is not solved, return a message
  printf("No solution found.");
}

int isSudokuSolved(int **grid) {
  // Check if the rows are solved
  for (int i = 0; i < MAX; i++) {
    int rowSum[MAX] = {0};
    for (int j = 0; j < MAX; j++) {
      rowSum[grid[i][j]]++;
    }
    for (int j = 0; j < MAX; j++) {
      if (rowSum[j] != 1) {
        return 0;
      }
    }
  }

  // Check if the columns are solved
  for (int j = 0; j < MAX; j++) {
    int columnSum[MAX] = {0};
    for (int i = 0; i < MAX; i++) {
      columnSum[grid[i][j]]++;
    }
    for (int i = 0; i < MAX; i++) {
      if (columnSum[i] != 1) {
        return 0;
      }
    }
  }

  // Check if the 3x3 blocks are solved
  for (int i = 0; i < MAX; i++) {
    for (int j = 0; j < MAX; j++) {
      int blockSum[MAX] = {0};
      int x = i / 3;
      int y = j / 3;
      for (int a = x * 3; a < x * 3 + 3; a++) {
        for (int b = y * 3; b < y * 3 + 3; b++) {
          blockSum[grid[a][b]]++;
        }
      }
      for (int b = 0; b < MAX; b++) {
        if (blockSum[b] != 1) {
          return 0;
        }
      }
    }
  }

  // If all the conditions are met, return 1
  return 1;
}

int isValid(int **grid, int i, int j, int n) {
  // Check if the number is already used in the row
  for (int a = 0; a < MAX; a++) {
    if (grid[i][a] == n) {
      return 0;
    }
  }

  // Check if the number is already used in the column
  for (int b = 0; b < MAX; b++) {
    if (grid[b][j] == n) {
      return 0;
    }
  }

  // Check if the number is already used in the block
  int x = i / 3;
  int y = j / 3;
  for (int a = x * 3; a < x * 3 + 3; a++) {
    for (int b = y * 3; b < y * 3 + 3; b++) {
      if (grid[a][b] == n) {
        return 0;
      }
    }
  }

  // If the number is not used, return 1
  return 1;
}