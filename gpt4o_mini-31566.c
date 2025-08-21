//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: excited
#include <stdio.h>
#include <stdbool.h>

#define N 9 // Size of the Sudoku grid

// Function prototypes
bool solveSudoku(int grid[N][N]);
bool isSafe(int grid[N][N], int row, int col, int num);
void printGrid(int grid[N][N]);
bool findEmptyLocation(int grid[N][N], int *row, int *col);

// The main function that sets up the Sudoku puzzle
int main() {
    // Exciting sample Sudoku grid (0 represents empty cells)
    int grid[N][N] = {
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

    printf("Original Sudoku Grid:\n");
    printGrid(grid);

    if (solveSudoku(grid)) {
        printf("\nSolved Sudoku Grid:\n");
        printGrid(grid);
    } else {
        printf("No solution exists!");
    }

    return 0;
}

// Function to solve the Sudoku puzzle 
bool solveSudoku(int grid[N][N]) {
    int row, col;

    // If there is no empty space, the puzzle is solved!
    if (!findEmptyLocation(grid, &row, &col)) {
        return true;
    }

    // Try digits from 1 to 9
    for (int num = 1; num <= 9; num++) {
        // Check if it's safe to place 'num'
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Make the move

            // Continue with the next empty location
            if (solveSudoku(grid)) {
                return true;
            }

            // Backtrack if needed
            grid[row][col] = 0; // Undo the move
        }
    }
    return false; // No valid number found, return false
}

// Function to check if it's safe to place num in the given position
bool isSafe(int grid[N][N], int row, int col, int num) {
    // Check the row and column
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num || grid[x][col] == num) {
            return false;
        }
    }

    // Check the 3x3 box
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }
    return true; // Safe to place num
}

// Function to print the Sudoku grid
void printGrid(int grid[N][N]) {
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            printf("%d ", grid[r][d]);
        }
        printf("\n");
    }
}

// Function to find an empty location in the Sudoku grid
bool findEmptyLocation(int grid[N][N], int *row, int *col) {
    for (*row = 0; *row < N; *row++) {
        for (*col = 0; *col < N; *col++) {
            if (grid[*row][*col] == 0) {
                return true; // Found an empty space
            }
        }
    }
    return false; // No empty space found
}