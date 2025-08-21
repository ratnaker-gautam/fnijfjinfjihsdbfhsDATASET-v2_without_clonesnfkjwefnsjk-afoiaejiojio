//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 9

void printGrid(int grid[SIZE][SIZE]);
bool isSafe(int grid[SIZE][SIZE], int row, int col, int num);
bool solveSudoku(int grid[SIZE][SIZE]);
bool findEmptyLocation(int grid[SIZE][SIZE], int *row, int *col);
bool isValidInput(int grid[SIZE][SIZE]);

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

    if (!isValidInput(grid)) {
        printf("Invalid Sudoku board. Please correct the input.\n");
        return EXIT_FAILURE;
    }

    printf("Sudoku grid before solving:\n");
    printGrid(grid);

    if (solveSudoku(grid)) {
        printf("\nSolved Sudoku grid:\n");
        printGrid(grid);
    } else {
        printf("No solution exists for the given Sudoku puzzle.\n");
    }

    return EXIT_SUCCESS;
}

void printGrid(int grid[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
}

bool isSafe(int grid[SIZE][SIZE], int row, int col, int num) {
    for (int x = 0; x < SIZE; x++) {
        if (grid[row][x] == num || grid[x][col] == num) {
            return false;
        }
    }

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

bool solveSudoku(int grid[SIZE][SIZE]) {
    int row, col;
    if (!findEmptyLocation(grid, &row, &col)) {
        return true; // Puzzle solved
    }

    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;
            if (solveSudoku(grid)) {
                return true;
            }
            grid[row][col] = 0; // Reset on backtrack
        }
    }
    return false; // Trigger backtracking
}

bool findEmptyLocation(int grid[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (grid[*row][*col] == 0) {
                return true; // Found an empty location
            }
        }
    }
    return false; // No empty location found
}

bool isValidInput(int grid[SIZE][SIZE]) {
    bool seen[SIZE + 1]; // Seen array to track numbers from 1-9
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] < 0 || grid[i][j] > 9) {
                return false; // Invalid number found
            }
            if (grid[i][j] != 0) {
                // Check if the number has already been seen in the row
                for (int k = 1; k <= SIZE; k++) {
                    seen[k] = false;
                }
                for (int k = 0; k < SIZE; k++) {
                    if (grid[i][k] != 0 && seen[grid[i][k]]) {
                        return false; // Duplicate found
                    }
                    seen[grid[i][k]] = true;
                }
                // Check for column duplicates
                for (int k = 1; k <= SIZE; k++) {
                    seen[k] = false;
                }
                for (int k = 0; k < SIZE; k++) {
                    if (grid[k][j] != 0 && seen[grid[k][j]]) {
                        return false; // Duplicate found
                    }
                    seen[grid[k][j]] = true;
                }
            }
        }
    }
    return true; // Input is valid
}