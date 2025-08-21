//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: realistic
/*
 * Sudoku solver example program
 *
 * This program takes a partially filled Sudoku grid and tries to find a solution.
 * The grid is represented as a 9x9 matrix, where each element is an integer in the
 * range 0-9. If an element is 0, it represents an empty cell.
 */

#include <stdio.h>

// Function to check if a number is present in a row, column or box
int check_number(int grid[9][9], int row, int col, int num) {
    // Check row
    for (int i = 0; i < 9; i++) {
        if (grid[row][i] == num) {
            return 1;
        }
    }

    // Check column
    for (int i = 0; i < 9; i++) {
        if (grid[i][col] == num) {
            return 1;
        }
    }

    // Check box
    int row_start = row - row % 3;
    int col_start = col - col % 3;
    for (int i = row_start; i < row_start + 3; i++) {
        for (int j = col_start; j < col_start + 3; j++) {
            if (grid[i][j] == num) {
                return 1;
            }
        }
    }

    return 0;
}

// Function to solve a Sudoku grid
void solve_sudoku(int grid[9][9]) {
    // Find the next empty cell with the lowest number of possibilities
    int row = -1;
    int col = -1;
    int num = 10;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (grid[i][j] == 0) {
                int count = 0;
                for (int k = 1; k <= 9; k++) {
                    if (!check_number(grid, i, j, k)) {
                        count++;
                    }
                }
                if (count < num) {
                    row = i;
                    col = j;
                    num = count;
                }
            }
        }
    }

    // If no empty cells are found, the grid is solved
    if (row == -1) {
        return;
    }

    // Try each possible number in the cell
    for (int i = 1; i <= 9; i++) {
        if (!check_number(grid, row, col, i)) {
            grid[row][col] = i;
            solve_sudoku(grid);
            if (grid[row][col] != 0) {
                return;
            }
        }
    }

    // If no solution is found, reset the cell to 0
    grid[row][col] = 0;
}

// Main function
int main() {
    // Initialize the Sudoku grid
    int grid[9][9] = {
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

    // Solve the Sudoku grid
    solve_sudoku(grid);

    // Print the solved grid
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}