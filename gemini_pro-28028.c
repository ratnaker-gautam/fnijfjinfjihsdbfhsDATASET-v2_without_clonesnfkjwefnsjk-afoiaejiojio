//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

// A sudoku puzzle is a 9x9 grid of numbers, where each row, column, and 3x3 subgrid must contain all the numbers from 1 to 9.
// This program solves sudoku puzzles using a backtracking algorithm.

// The sudoku puzzle to be solved.
int puzzle[9][9] = {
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

// The function to print the sudoku puzzle.
void print_puzzle(int puzzle[9][9]) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", puzzle[i][j]);
        }
        printf("\n");
    }
}

// The function to check if a number is safe to place in a given cell.
int is_safe(int puzzle[9][9], int row, int col, int num) {
    // Check if the number is already present in the row.
    for (int i = 0; i < 9; i++) {
        if (puzzle[row][i] == num) {
            return 0;
        }
    }

    // Check if the number is already present in the column.
    for (int j = 0; j < 9; j++) {
        if (puzzle[j][col] == num) {
            return 0;
        }
    }

    // Check if the number is already present in the 3x3 subgrid.
    int start_row = row - row % 3;
    int start_col = col - col % 3;
    for (int i = start_row; i < start_row + 3; i++) {
        for (int j = start_col; j < start_col + 3; j++) {
            if (puzzle[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

// The function to solve the sudoku puzzle using backtracking.
int solve_puzzle(int puzzle[9][9]) {
    // Find an empty cell.
    int row, col;
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            if (puzzle[row][col] == 0) {
                goto found_empty_cell;
            }
        }
    }
    return 1;  // No empty cell found, the puzzle is solved.

found_empty_cell:

    // Try all possible numbers for the empty cell.
    for (int num = 1; num <= 9; num++) {
        // Check if the number is safe to place in the cell.
        if (is_safe(puzzle, row, col, num)) {
            // Place the number in the cell.
            puzzle[row][col] = num;

            // Recursively solve the puzzle.
            if (solve_puzzle(puzzle)) {
                return 1;  // The puzzle is solved.
            }

            // The puzzle is not solved, reset the cell.
            puzzle[row][col] = 0;
        }
    }

    // No valid number could be placed in the cell, return false.
    return 0;
}

int main() {
    // Solve the puzzle.
    if (solve_puzzle(puzzle)) {
        printf("The puzzle has been solved:\n");
        print_puzzle(puzzle);
    } else {
        printf("The puzzle could not be solved.\n");
    }

    return 0;
}