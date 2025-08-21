//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: realistic
/*
 * Sudoku Solver
 *
 * This program solves a given Sudoku puzzle using a recursive backtracking algorithm.
 * It takes the puzzle as input in the form of a 9x9 matrix, where each cell is a digit from 1 to 9.
 * The program returns a solution if one exists, or an empty matrix if no solution exists.
 */

#include <stdio.h>

// Function to check if a given digit is valid in a given row and column
int is_valid(int row, int col, int digit, int matrix[9][9]) {
    // Check if the digit is already present in the row
    for (int i = 0; i < 9; i++) {
        if (matrix[row][i] == digit) {
            return 0;
        }
    }

    // Check if the digit is already present in the column
    for (int i = 0; i < 9; i++) {
        if (matrix[i][col] == digit) {
            return 0;
        }
    }

    // Check if the digit is already present in the 3x3 sub-matrix
    int row_start = row - row % 3;
    int col_start = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (matrix[i + row_start][j + col_start] == digit) {
                return 0;
            }
        }
    }

    // If none of the above conditions are met, the digit is valid
    return 1;
}

// Function to solve the Sudoku puzzle using backtracking
int solve(int matrix[9][9]) {
    // Find the first empty cell (row, col)
    int row = 0, col = 0;
    while (row < 9 && col < 9) {
        if (matrix[row][col] == 0) {
            break;
        }
        col++;
        if (col == 9) {
            row++;
            col = 0;
        }
    }

    // If all cells are filled, the puzzle is solved
    if (row == 9 && col == 9) {
        return 1;
    }

    // Try all possible digits (1 to 9) for the current cell
    for (int digit = 1; digit <= 9; digit++) {
        // Check if the digit is valid in the current cell
        if (is_valid(row, col, digit, matrix)) {
            // Fill the cell with the current digit
            matrix[row][col] = digit;

            // Recursively solve the rest of the puzzle
            if (solve(matrix)) {
                return 1;
            }

            // If no solution exists, backtrack and try the next digit
            matrix[row][col] = 0;
        }
    }

    // If all digits are tried and no solution exists, return 0
    return 0;
}

int main() {
    // Initialize the Sudoku puzzle
    int puzzle[9][9] = {
        {3, 0, 6, 5, 0, 8, 4, 0, 0},
        {5, 2, 0, 0, 0, 0, 0, 0, 0},
        {0, 8, 7, 0, 0, 0, 0, 3, 1},
        {0, 0, 3, 0, 1, 0, 0, 8, 0},
        {9, 0, 0, 8, 6, 3, 0, 0, 5},
        {0, 5, 0, 0, 9, 0, 6, 0, 0},
        {1, 3, 0, 0, 0, 0, 2, 5, 0},
        {0, 0, 0, 0, 0, 0, 0, 7, 4},
        {0, 0, 5, 2, 0, 6, 3, 0, 0}
    };

    // Solve the puzzle using backtracking
    solve(puzzle);

    // Print the solution
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", puzzle[i][j]);
        }
        printf("\n");
    }

    return 0;
}