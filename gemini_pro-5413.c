//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: light-weight
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

// Sudoku puzzle grid
int grid[9][9];

// Function to check if a number is valid in a given cell
bool is_valid(int num, int row, int col) {
    // Check row
    for (int i = 0; i < 9; i++) {
        if (grid[row][i] == num) {
            return false;
        }
    }

    // Check column
    for (int i = 0; i < 9; i++) {
        if (grid[i][col] == num) {
            return false;
        }
    }

    // Check 3x3 subgrid
    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (grid[i][j] == num) {
                return false;
            }
        }
    }

    return true;
}

// Recursive function to solve the Sudoku puzzle
bool solve() {
    // Find the first empty cell
    int row, col;
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            if (grid[row][col] == 0) {
                goto found;
            }
        }
    }
    return true;

found:
    // Try all possible numbers for the empty cell
    for (int num = 1; num <= 9; num++) {
        if (is_valid(num, row, col)) {
            grid[row][col] = num;

            // Recursively solve the rest of the puzzle
            if (solve()) {
                return true;
            } else {
                // Backtrack if the recursive call fails
                grid[row][col] = 0;
            }
        }
    }

    // No valid number found for the empty cell
    return false;
}

// Function to print the solved Sudoku puzzle
void print_grid() {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the Sudoku puzzle grid
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            grid[i][j] = 0;
        }
    }

    // Read the puzzle from the user
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            scanf("%d ", &grid[i][j]);
        }
    }

    // Solve the Sudoku puzzle
    if (solve()) {
        // Print the solved puzzle
        print_grid();
    } else {
        // Puzzle could not be solved
        printf("No solution found.\n");
    }

    return 0;
}