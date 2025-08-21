//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// 9x9 Sudoku grid
int grid[9][9];

// Function to check if a number is safe to place in a cell
int isSafe(int row, int col, int num) {
    // Check row
    for (int i = 0; i < 9; i++) {
        if (grid[row][i] == num) {
            return 0;
        }
    }

    // Check column
    for (int i = 0; i < 9; i++) {
        if (grid[i][col] == num) {
            return 0;
        }
    }

    // Check 3x3 box
    int boxRow = row / 3;
    int boxCol = col / 3;
    for (int i = boxRow * 3; i < boxRow * 3 + 3; i++) {
        for (int j = boxCol * 3; j < boxCol * 3 + 3; j++) {
            if (grid[i][j] == num) {
                return 0;
            }
        }
    }

    // If all checks pass, it's safe to place the number
    return 1;
}

// Function to solve the Sudoku grid using backtracking
int solveSudoku() {
    // Find an empty cell
    int row, col;
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            if (grid[row][col] == 0) {
                goto found;
            }
        }
    }
    return 1; // No empty cells, Sudoku is solved

found:
    // Try all possible numbers for the empty cell
    for (int num = 1; num <= 9; num++) {
        if (isSafe(row, col, num)) {
            // Place the number in the cell
            grid[row][col] = num;

            // Recursively solve the rest of the grid
            if (solveSudoku()) {
                return 1; // Sudoku is solved
            } else {
                // If the rest of the grid can't be solved, remove the number from the cell
                grid[row][col] = 0;
            }
        }
    }

    // If none of the possible numbers work, there is no solution
    return 0;
}

// Function to print the Sudoku grid
void printSudoku() {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the Sudoku grid
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            grid[i][j] = 0;
        }
    }

    // Read the Sudoku puzzle from user
    printf("Enter the Sudoku puzzle:\n");
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            scanf("%d", &grid[i][j]);
        }
    }

    // Solve the Sudoku puzzle
    if (solveSudoku()) {
        printf("The solved Sudoku puzzle is:\n");
        printSudoku();
    } else {
        printf("No solution exists for the given Sudoku puzzle.\n");
    }

    return 0;
}