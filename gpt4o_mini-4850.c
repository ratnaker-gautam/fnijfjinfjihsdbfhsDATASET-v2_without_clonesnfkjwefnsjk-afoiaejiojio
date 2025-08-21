//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 9

// Function prototypes
bool isSafe(int grid[SIZE][SIZE], int row, int col, int num);
bool solveSudoku(int grid[SIZE][SIZE]);
void printGrid(int grid[SIZE][SIZE]);
bool findEmptyLocation(int grid[SIZE][SIZE], int *row, int *col);
bool isNumInRow(int grid[SIZE][SIZE], int row, int num);
bool isNumInCol(int grid[SIZE][SIZE], int col, int num);
bool isNumInBox(int grid[SIZE][SIZE], int startRow, int startCol, int num);

// Main function
int main() {
    int grid[SIZE][SIZE] = {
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

    printf("Sudoku Puzzle:\n");
    printGrid(grid);

    if (solveSudoku(grid)) {
        printf("\nSolved Sudoku:\n");
        printGrid(grid);
    } else {
        printf("\nNo solution exists.\n");
    }

    return 0;
}

// Print the Sudoku grid
void printGrid(int grid[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
}

// Find an empty location in the grid
bool findEmptyLocation(int grid[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (grid[*row][*col] == 0) {
                return true;
            }
        }
    }
    return false;
}

// Check if a number is safe to place in the row
bool isNumInRow(int grid[SIZE][SIZE], int row, int num) {
    for (int col = 0; col < SIZE; col++) {
        if (grid[row][col] == num) {
            return true;
        }
    }
    return false;
}

// Check if a number is safe to place in the column
bool isNumInCol(int grid[SIZE][SIZE], int col, int num) {
    for (int row = 0; row < SIZE; row++) {
        if (grid[row][col] == num) {
            return true;
        }
    }
    return false;
}

// Check if a number is safe to place in the 3x3 box
bool isNumInBox(int grid[SIZE][SIZE], int startRow, int startCol, int num) {
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (grid[row + startRow][col + startCol] == num) {
                return true;
            }
        }
    }
    return false;
}

// Check if placing a number in a cell is a safe move
bool isSafe(int grid[SIZE][SIZE], int row, int col, int num) {
    return !isNumInRow(grid, row, num) &&
           !isNumInCol(grid, col, num) &&
           !isNumInBox(grid, row - row % 3, col - col % 3, num);
}

// Solve the Sudoku using backtracking
bool solveSudoku(int grid[SIZE][SIZE]) {
    int row, col;

    if (!findEmptyLocation(grid, &row, &col)) {
        return true; // Sudoku is solved
    }

    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Make tentative assignment

            if (solveSudoku(grid)) { // Recursively attempt to solve
                return true;
            }

            grid[row][col] = 0; // Reset on backtrack
        }
    }
    return false; // Triggers backtracking
}