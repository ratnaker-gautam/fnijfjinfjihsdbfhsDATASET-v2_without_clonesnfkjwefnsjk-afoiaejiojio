//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: irregular
#include <stdio.h>
#include <stdbool.h>
#define N 9

// Function Declarations
void printGrid(int grid[N][N]);
bool unassignedLocation(int grid[N][N], int *row, int *col);
bool isSafe(int grid[N][N], int row, int col, int num);
bool solveSudoku(int grid[N][N]);

// Main Function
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

    printf("Sudoku Puzzle to Solve:\n");
    printGrid(grid);
    
    if (solveSudoku(grid) == true) {
        printf("\nSolved Sudoku:\n");
        printGrid(grid);
    } else
        printf("No solution exists\n");
    
    return 0;
}

// Function to print the Sudoku grid
void printGrid(int grid[N][N]) {
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++)
            printf("%d ", grid[r][d]);
        printf("\n");
    }
}

// Function to find an unassigned location in Sudoku grid
bool unassignedLocation(int grid[N][N], int *row, int *col) {
    for (*row = 0; *row < N; (*row)++) {
        for (*col = 0; *col < N; (*col)++) {
            if (grid[*row][*col] == 0)
                return true;
        }
    }
    return false;
}

// Function to check whether it is safe to assign a number to a given location
bool isSafe(int grid[N][N], int row, int col, int num) {
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num) return false;
        if (grid[x][col] == num) return false;
        if (grid[3 * (row / 3) + x / 3][3 * (col / 3) + x % 3] == num) return false;
    }
    return true;
}

// Solve the Sudoku puzzle recursively
bool solveSudoku(int grid[N][N]) {
    int row, col;

    if (!unassignedLocation(grid, &row, &col))
        return true; // puzzle solved

    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;

            // Recursion
            if (solveSudoku(grid))
                return true;
            // Undo assignment (backtrack)
            grid[row][col] = 0;
        }
    }
    return false; // trigger backtracking
}