//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: brave
#include <stdio.h>
#include <stdlib.h>

#define SIZE 9

// Function prototypes
void printGrid(int grid[SIZE][SIZE]);
int isSafe(int grid[SIZE][SIZE], int row, int col, int num);
int solveSudoku(int grid[SIZE][SIZE]);
int findEmptyLocation(int grid[SIZE][SIZE], int *row, int *col);

// Main program entry point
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

    printf("Sudoku puzzle:\n");
    printGrid(grid);

    if (solveSudoku(grid)) {
        printf("\nSudoku solution:\n");
        printGrid(grid);
    } else {
        printf("\nNo solution exists!\n");
    }

    return 0;
}

// Function to print the Sudoku grid
void printGrid(int grid[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
}

// Function to check if a number can be placed in the specified grid location
int isSafe(int grid[SIZE][SIZE], int row, int col, int num) {
    for (int x = 0; x < SIZE; x++) {
        if (grid[row][x] == num || grid[x][col] == num || 
            grid[row - row % 3 + x / 3][col - col % 3 + x % 3] == num) {
            return 0; // Not safe
        }
    }
    return 1; // Safe
}

// Function to solve Sudoku using backtracking
int solveSudoku(int grid[SIZE][SIZE]) {
    int row, col;

    if (!findEmptyLocation(grid, &row, &col)) {
        return 1; // Solved
    }

    for (int num = 1; num <= SIZE; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;

            if (solveSudoku(grid)) {
                return 1;
            }

            grid[row][col] = 0; // Reset on backtrack
        }
    }
    return 0; // Trigger backtracking
}

// Function to find an empty location in the Sudoku grid
int findEmptyLocation(int grid[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (grid[*row][*col] == 0) {
                return 1; // Found an empty space
            }
        }
    }
    return 0; // No empty space found
}