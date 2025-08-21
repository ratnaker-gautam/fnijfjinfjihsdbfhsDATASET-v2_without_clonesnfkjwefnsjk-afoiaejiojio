//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: scalable
#include <stdio.h>
#include <stdbool.h>

#define SIZE 9

// Function declarations
void printBoard(int grid[SIZE][SIZE]);
bool isSafe(int grid[SIZE][SIZE], int row, int col, int num);
bool solveSudoku(int grid[SIZE][SIZE]);

int main() {
    // Sample Sudoku board with 0s representing empty spaces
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

    if (solveSudoku(grid)) {
        printf("Sudoku solved successfully:\n");
        printBoard(grid);
    } else {
        printf("No solution exists.\n");
    }

    return 0;
}

// Function to print the Sudoku board
void printBoard(int grid[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
}

// Check if it's safe to place a number in the cell
bool isSafe(int grid[SIZE][SIZE], int row, int col, int num) {
    // Check row and column
    for (int x = 0; x < SIZE; x++) {
        if (grid[row][x] == num || grid[x][col] == num) {
            return false;
        }
    }

    // Check the 3x3 box
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }

    return true;
}

// Solve Sudoku using backtracking
bool solveSudoku(int grid[SIZE][SIZE]) {
    int row, col, findEmpty = 1;
    
    // Find an empty cell
    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            if (grid[row][col] == 0) {
                findEmpty = 0;
                break;
            }
        }
        if (!findEmpty) break;
    }

    // If no empty space is found, the Sudoku is solved
    if (findEmpty) return true;

    // Attempt to place numbers from 1 to 9
    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Place number

            // Recursively attempt to fill the next empty cell
            if (solveSudoku(grid)) {
                return true;
            }

            // Backtrack if placing num doesn't lead to a solution
            grid[row][col] = 0;
        }
    }

    return false; // Triggers backtrack
}