//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: ultraprecise
#include <stdio.h>
#include <stdbool.h>

#define N 9

// Function to check if a number can be placed in the given position
bool isSafe(int grid[N][N], int row, int col, int num) {
    // Check the row
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num)
            return false;
    }

    // Check the column
    for (int x = 0; x < N; x++) {
        if (grid[x][col] == num)
            return false;
    }

    // Check the 3x3 box
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num)
                return false;
        }
    }
    
    return true;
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

// Function to find an empty position in the grid
bool findEmptyLocation(int grid[N][N], int* row, int* col) {
    for (*row = 0; *row < N; (*row)++) {
        for (*col = 0; *col < N; (*col)++) {
            if (grid[*row][*col] == 0)
                return true;
        }
    }
    return false;
}

// Backtracking function to solve the Sudoku
bool solveSudoku(int grid[N][N]) {
    int row, col;

    // If there is no empty location, we are done
    if (!findEmptyLocation(grid, &row, &col))
        return true;

    // Attempt digits 1 to 9
    for (int num = 1; num <= N; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;

            // Recur to check if this current assignment leads to a solution
            if (solveSudoku(grid))
                return true;
        }

        // If assigning num doesn't lead to a solution, reset and try again
        grid[row][col] = 0;
    }

    return false; // trigger backtracking
}

// Driver code
int main() {
    // Example Sudoku puzzle (0 represents an empty cell)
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

    printf("Sudoku Puzzle:\n");
    printGrid(grid);

    if (solveSudoku(grid)) {
        printf("\nSolved Sudoku:\n");
        printGrid(grid);
    } else {
        printf("\nNo solution exists\n");
    }

    return 0;
}