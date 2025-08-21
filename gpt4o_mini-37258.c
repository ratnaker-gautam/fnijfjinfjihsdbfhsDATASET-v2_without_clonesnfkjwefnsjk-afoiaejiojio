//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: scalable
#include <stdio.h>
#include <stdbool.h>

#define N 9

// Function prototypes
void printGrid(int grid[N][N]);
bool isSafe(int grid[N][N], int row, int col, int num);
bool findEmptyLocation(int grid[N][N], int *row, int *col);
bool solveSudoku(int grid[N][N]);

int main() {
    // A sample Sudoku puzzle (0 means empty)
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
        printf("\nNo solution exists\n");
    }
    
    return 0;
}

// Function to print the Sudoku grid
void printGrid(int grid[N][N]) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++)
            printf("%d ", grid[row][col]);
        printf("\n");
    }
}

// Check if it's safe to place a number in a specific location
bool isSafe(int grid[N][N], int row, int col, int num) {
    // Check if the number is not in the given row and column
    for (int x = 0; x < N; x++)
        if (grid[row][x] == num || grid[x][col] == num)
            return false;

    // Check if the number is in the current 3x3 box
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (grid[i + startRow][j + startCol] == num)
                return false;

    return true;
}

// Find an empty location (indicated by 0) in the grid
bool findEmptyLocation(int grid[N][N], int *row, int *col) {
    for (*row = 0; *row < N; (*row)++)
        for (*col = 0; *col < N; (*col)++)
            if (grid[*row][*col] == 0)
                return true;
    return false;
}

// Solve the Sudoku puzzle using Backtracking
bool solveSudoku(int grid[N][N]) {
    int row, col;

    // Check if there's an empty location
    if (!findEmptyLocation(grid, &row, &col))
        return true; // Puzzle solved

    // Try digits 1 to 9
    for (int num = 1; num <= 9; num++) {
        // Check if it is safe to place the number
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Place the number
            
            // Recursively call to solve the rest of the grid
            if (solveSudoku(grid))
                return true;
            
            // If placing the number didn't lead to a solution, reset it
            grid[row][col] = 0;
        }
    }
    return false; // Trigger backtracking
}