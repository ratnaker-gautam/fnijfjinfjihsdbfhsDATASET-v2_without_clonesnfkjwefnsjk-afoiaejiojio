//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: shape shifting
#include <stdio.h>
#include <stdbool.h>

#define N 9

// Function prototypes
void printGrid(int grid[N][N]);
bool isSafe(int grid[N][N], int row, int col, int num);
bool findEmptyLocation(int grid[N][N], int *row, int *col);
bool solveSudoku(int grid[N][N]);

// The main function
int main() {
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
        printf("\nNo Solution Exists.\n");
    }
    return 0;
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

// Check if placing the number num in grid[row][col] is valid
bool isSafe(int grid[N][N], int row, int col, int num) {
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num || grid[x][col] == num || grid[(row - row % 3) + x / 3][(col - col % 3) + x % 3] == num) {
            return false;
        }
    }
    return true;
}

// Find an empty location in the Sudoku grid
bool findEmptyLocation(int grid[N][N], int *row, int *col) {
    for (*row = 0; *row < N; (*row)++) {
        for (*col = 0; *col < N; (*col)++) {
            if (grid[*row][*col] == 0) {
                return true;
            }
        }
    }
    return false;
}

// Solve the Sudoku using Backtracking
bool solveSudoku(int grid[N][N]) {
    int row, col;

    if (!findEmptyLocation(grid, &row, &col)) {
        return true; // Puzzle solved
    }

    for (int num = 1; num <= N; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Try this number

            if (solveSudoku(grid)) {
                return true; // If success, return true
            }

            grid[row][col] = 0; // Backtrack
        }
    }
    return false; // Trigger backtracking
}