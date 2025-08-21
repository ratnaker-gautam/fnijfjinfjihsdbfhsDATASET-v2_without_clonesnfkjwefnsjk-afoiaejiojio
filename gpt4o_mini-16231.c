//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: invasive
#include <stdio.h>
#include <stdbool.h>

#define N 9

// Function prototypes
bool searchEmptyLocation(int grid[N][N], int *row, int *col);
bool isSafe(int grid[N][N], int row, int col, int num);
void printGrid(int grid[N][N]);
bool solveSudoku(int grid[N][N]);

// Function to print the Sudoku grid
void printGrid(int grid[N][N]) {
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            printf("%d ", grid[r][d]);
        }
        printf("\n");
    }
}

// Function to check if it's safe to place num in grid[row][col]
bool isSafe(int grid[N][N], int row, int col, int num) {
    // Check row and column
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num || grid[x][col] == num) {
            return false;
        }
    }

    // Check 3x3 box
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }
    return true;
}

// Function to find an empty location in the grid
bool searchEmptyLocation(int grid[N][N], int *row, int *col) {
    for (*row = 0; *row < N; (*row)++) {
        for (*col = 0; *col < N; (*col)++) {
            if (grid[*row][*col] == 0) {
                return true;
            }
        }
    }
    return false;
}

// Recursive function to solve Sudoku
bool solveSudoku(int grid[N][N]) {
    int row, col;
    
    // If no empty location is found, Sudoku is solved
    if (!searchEmptyLocation(grid, &row, &col)) {
        return true;
    }

    // Try digits from 1 to 9
    for (int num = 1; num <= N; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;  // Assigning num to the empty location

            // Recursively try to solve the rest of the grid
            if (solveSudoku(grid)) {
                return true;
            }
            
            // Backtrack if num doesn't lead to a solution
            grid[row][col] = 0;  
        }
    }
    return false;  // Triggers backtracking
}

// Main function
int main() {
    // Example Sudoku grid with 0s as placeholders for empty cells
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
        printf("No solution exists\n");
    }

    return 0;
}