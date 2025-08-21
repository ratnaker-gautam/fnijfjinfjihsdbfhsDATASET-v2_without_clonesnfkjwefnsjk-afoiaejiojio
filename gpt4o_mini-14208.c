//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 9
#define UNASSIGNED 0

// Function Prototypes
void printGrid(int grid[SIZE][SIZE]);
bool findUnassignedLocation(int grid[SIZE][SIZE], int *row, int *col);
bool isSafe(int grid[SIZE][SIZE], int row, int col, int num);
bool solveSudoku(int grid[SIZE][SIZE]);

// This function takes a partially filled 9x9 grid and attempts to solve it
bool solveSudoku(int grid[SIZE][SIZE]) {
    int row, col;

    // If there is no unassigned location, we are done
    if (!findUnassignedLocation(grid, &row, &col))
        return true; // success

    // Try digits from 1 to 9
    for (int num = 1; num <= 9; num++) {
        // Check if it's safe to place the digit
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Place the number

            // Recur to see if this leads to a solution
            if (solveSudoku(grid))
                return true;

            // If not, reset and try again
            grid[row][col] = UNASSIGNED;
        }
    }
    return false; // Trigger backtracking
}

// Checks if it's safe to place num in grid[row][col]
bool isSafe(int grid[SIZE][SIZE], int row, int col, int num) {
    // Check if the number is in the same row or column
    for (int x = 0; x < SIZE; x++) {
        if (grid[row][x] == num || grid[x][col] == num)
            return false;
    }

    // Check if the number is in the same 3x3 box
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int r = 0; r < 3; r++) {
        for (int d = 0; d < 3; d++) {
            if (grid[r + startRow][d + startCol] == num)
                return false;
        }
    }
    return true; // It's safe
}

// Finds an unassigned location in the grid
bool findUnassignedLocation(int grid[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (grid[*row][*col] == UNASSIGNED)
                return true; // Return first empty cell found
        }
    }
    return false; // No unassigned locations
}

// Print the Sudoku grid
void printGrid(int grid[SIZE][SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int d = 0; d < SIZE; d++) {
            printf("%d ", grid[r][d]);
        }
        printf("\n");
    }
}

// Main function to demonstrate the Sudoku solver
int main() {
    // Define a sudoku puzzle (0s represent unassigned cells)
    int grid[SIZE][SIZE] = {
        {5, 3, UNASSIGNED, UNASSIGNED, 7, UNASSIGNED, UNASSIGNED, UNASSIGNED, UNASSIGNED},
        {6, UNASSIGNED, UNASSIGNED, 1, 9, 5, UNASSIGNED, UNASSIGNED, UNASSIGNED},
        {UNASSIGNED, 9, 8, UNASSIGNED, UNASSIGNED, UNASSIGNED, UNASSIGNED, 6, UNASSIGNED},
        {8, UNASSIGNED, UNASSIGNED, UNASSIGNED, 6, UNASSIGNED, UNASSIGNED, UNASSIGNED, 3},
        {4, UNASSIGNED, UNASSIGNED, 8, UNASSIGNED, 3, UNASSIGNED, UNASSIGNED, 1},
        {7, UNASSIGNED, UNASSIGNED, UNASSIGNED, 2, UNASSIGNED, UNASSIGNED, UNASSIGNED, 6},
        {UNASSIGNED, 6, UNASSIGNED, UNASSIGNED, UNASSIGNED, UNASSIGNED, 2, 8, UNASSIGNED},
        {UNASSIGNED, UNASSIGNED, UNASSIGNED, 4, 1, 9, UNASSIGNED, UNASSIGNED, 5},
        {UNASSIGNED, UNASSIGNED, UNASSIGNED, UNASSIGNED, 8, UNASSIGNED, UNASSIGNED, 7, 9}
    };

    printf("Sudoku Puzzle:\n");
    printGrid(grid);

    if (solveSudoku(grid))
        printf("\nSolved Sudoku:\n");
    else
        printf("\nNo solution exists!\n");

    printGrid(grid);
    return 0;
}