//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 9

// Function to print the sudoku
void print_sudoku(int sudoku[SIZE][SIZE]) {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%d ", sudoku[i][j]);
    }
    printf("\n");
  }
}

// Function to check if the sudoku is solved
int is_solved(int sudoku[SIZE][SIZE]) {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (sudoku[i][j] == 0) {
        return 0;
      }
    }
  }
  return 1;
}

// Function to check if a number is safe to place in a cell
int is_safe(int sudoku[SIZE][SIZE], int row, int col, int num) {
  // Check if the number is already present in the row
  for (int i = 0; i < SIZE; i++) {
    if (sudoku[row][i] == num) {
      return 0;
    }
  }

  // Check if the number is already present in the column
  for (int i = 0; i < SIZE; i++) {
    if (sudoku[i][col] == num) {
      return 0;
    }
  }

  // Check if the number is already present in the 3x3 box
  int box_row = row / 3;
  int box_col = col / 3;
  for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
    for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
      if (sudoku[i][j] == num) {
        return 0;
      }
    }
  }

  // If the number is not present in any of the above cases, it is safe to place it in the cell
  return 1;
}

// Function to solve the sudoku
int solve_sudoku(int sudoku[SIZE][SIZE]) {
  int row, col;

  // Find the next empty cell
  for (row = 0; row < SIZE; row++) {
    for (col = 0; col < SIZE; col++) {
      if (sudoku[row][col] == 0) {
        goto found;
      }
    }
  }
  return 1; // If there are no empty cells, the sudoku is solved

found:
  // Try all possible numbers for the empty cell
  for (int num = 1; num <= SIZE; num++) {
    // If the number is safe to place in the cell
    if (is_safe(sudoku, row, col, num)) {
      // Place the number in the cell
      sudoku[row][col] = num;

      // Recursively solve the sudoku
      if (solve_sudoku(sudoku)) {
        return 1; // If the sudoku is solved, return true
      } else {
        // If the sudoku is not solved, reset the cell to 0
        sudoku[row][col] = 0;
      }
    }
  }

  // If none of the numbers are safe to place in the cell, the sudoku is not solvable
  return 0;
}

// Function to read the sudoku from a file
int read_sudoku(int sudoku[SIZE][SIZE], char *filename) {
  FILE *fp;
  char line[SIZE + 1];

  // Open the file
  fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("Error opening file");
    return -1;
  }

  // Read the sudoku from the file
  for (int i = 0; i < SIZE; i++) {
    if (fgets(line, SIZE + 1, fp) == NULL) {
      perror("Error reading file");
      fclose(fp);
      return -1;
    }

    // Convert the line to an array of integers
    for (int j = 0; j < SIZE; j++) {
      sudoku[i][j] = line[j] - '0';
    }
  }

  // Close the file
  fclose(fp);

  return 0;
}

// Function to write the sudoku to a file
int write_sudoku(int sudoku[SIZE][SIZE], char *filename) {
  FILE *fp;

  // Open the file
  fp = fopen(filename, "w");
  if (fp == NULL) {
    perror("Error opening file");
    return -1;
  }

  // Write the sudoku to the file
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      fprintf(fp, "%d", sudoku[i][j]);
    }
    fprintf(fp, "\n");
  }

  // Close the file
  fclose(fp);

  return 0;
}

int main() {
  int sudoku[SIZE][SIZE];

  // Read the sudoku from a file
  if (read_sudoku(sudoku, "sudoku.txt") != 0) {
    return -1;
  }

  // Print the original sudoku
  printf("Original sudoku:\n");
  print_sudoku(sudoku);

  // Solve the sudoku
  if (solve_sudoku(sudoku)) {
    // Print the solved sudoku
    printf("Solved sudoku:\n");
    print_sudoku(sudoku);
  } else {
    printf("The sudoku is not solvable.\n");
  }

  // Write the solved sudoku to a file
  if (write_sudoku(sudoku, "sudoku_solved.txt") != 0) {
    return -1;
  }

  return 0;
}