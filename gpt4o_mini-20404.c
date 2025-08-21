//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: futuristic
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 9
#define EMPTY 0

void printGrid(int grid[SIZE][SIZE]);
bool isSafe(int grid[SIZE][SIZE], int row, int col, int num);
bool solveSudoku(int grid[SIZE][SIZE]);
bool findEmptyLocation(int grid[SIZE][SIZE], int *row, int *col);

int main() {
    int grid[SIZE][SIZE] = {
        {5, 3, EMPTY, EMPTY, 7, EMPTY, EMPTY, EMPTY, EMPTY},
        {6, EMPTY, EMPTY, 1, 9, 5, EMPTY, EMPTY, EMPTY},
        {EMPTY, 9, 8, EMPTY, EMPTY, EMPTY, EMPTY, 6, EMPTY},
        {8, EMPTY, EMPTY, EMPTY, 6, EMPTY, EMPTY, EMPTY, 3},
        {4, EMPTY, EMPTY, 8, EMPTY, 3, EMPTY, EMPTY, 1},
        {7, EMPTY, EMPTY, EMPTY, 2, EMPTY, EMPTY, EMPTY, 6},
        {EMPTY, 6, EMPTY, EMPTY, EMPTY, EMPTY, 2, 8, EMPTY},
        {EMPTY, EMPTY, EMPTY, 4, 1, 9, EMPTY, EMPTY, 5},
        {EMPTY, EMPTY, EMPTY, EMPTY, 8, EMPTY, EMPTY, 7, 9}
    };

    printf("Initializing the Quantum Sudoku Solver...\n");
    printf("Current State of the Grid:\n");
    printGrid(grid);

    if (solveSudoku(grid) == true) {
        printf("\nThe Final Solution:\n");
        printGrid(grid);
    } else {
        printf("\nNo solution exists in this dimension...\n");
    }

    return 0;
}

void printGrid(int grid[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (grid[row][col] == EMPTY) {
                printf(". ");
            } else {
                printf("%d ", grid[row][col]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

bool isSafe(int grid[SIZE][SIZE], int row, int col, int num) {
    // Check row
    for (int x = 0; x < SIZE; x++)
        if (grid[row][x] == num)
            return false;

    // Check column
    for (int x = 0; x < SIZE; x++)
        if (grid[x][col] == num)
            return false;

    // Check 3x3 matrix
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (grid[i + startRow][j + startCol] == num)
                return false;

    return true;
}

bool solveSudoku(int grid[SIZE][SIZE]) {
    int row, col;

    // Check if there is any empty space
    if (!findEmptyLocation(grid, &row, &col))
        return true; // Puzzle solved

    // Try numbers 1 to 9
    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Assign num

            if (solveSudoku(grid))
                return true;

            // Reset on backtrack
            grid[row][col] = EMPTY;
        }
    }
    return false; // Trigger backtracking
}

bool findEmptyLocation(int grid[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (grid[*row][*col] == EMPTY)
                return true; // Found an empty location
        }
    }
    return false; // No empty locations
}