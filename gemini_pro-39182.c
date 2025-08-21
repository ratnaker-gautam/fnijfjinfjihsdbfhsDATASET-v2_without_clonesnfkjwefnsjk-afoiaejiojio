//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

// Sudoku puzzle grid
int grid[9][9];

// Function to check if a value is valid in a given cell
int valid(int row, int col, int val) {
    // Check row and column
    for (int i = 0; i < 9; i++) {
        if (grid[row][i] == val || grid[i][col] == val) {
            return 0;
        }
    }

    // Check 3x3 subgrid
    int box_row = row - row % 3;
    int box_col = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[box_row + i][box_col + j] == val) {
                return 0;
            }
        }
    }

    // Value is valid
    return 1;
}

// Recursive function to solve the puzzle
int solve(int row, int col) {
    // If we've reached the end of the grid, we're done
    if (row == 9) {
        return 1;
    }

    // If the cell already has a value, skip it
    if (grid[row][col] != 0) {
        return solve(row + (col + 1) / 9, (col + 1) % 9);
    }

    // Try all possible values for the cell
    for (int val = 1; val <= 9; val++) {
        if (valid(row, col, val)) {
            grid[row][col] = val;
            if (solve(row + (col + 1) / 9, (col + 1) % 9)) {
                return 1;
            }
        }
    }

    // No solution found, so reset the cell to 0
    grid[row][col] = 0;
    return 0;
}

// Main function
int main() {
    // Initialize the puzzle grid
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            grid[i][j] = 0;
        }
    }

    // Set the initial clues
    grid[0][0] = 5;
    grid[0][3] = 3;
    grid[0][6] = 1;
    grid[1][0] = 6;
    grid[1][7] = 2;
    grid[2][1] = 4;
    grid[2][8] = 3;
    grid[3][0] = 2;
    grid[3][2] = 6;
    grid[3][5] = 1;
    grid[4][0] = 1;
    grid[4][4] = 2;
    grid[4][8] = 6;
    grid[5][0] = 7;
    grid[5][6] = 4;
    grid[6][1] = 6;
    grid[6][7] = 3;
    grid[7][2] = 1;
    grid[7][5] = 8;
    grid[8][0] = 3;
    grid[8][6] = 5;
    grid[8][8] = 1;

    // Solve the puzzle
    if (solve(0, 0)) {
        // Print the solution
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }
    } else {
        printf("No solution found.\n");
    }

    return 0;
}