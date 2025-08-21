//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 9

void printGrid(int grid[SIZE][SIZE]);
bool findEmptyLocation(int grid[SIZE][SIZE], int *row, int *col);
bool isSafe(int grid[SIZE][SIZE], int row, int col, int num);
bool solveSudoku(int grid[SIZE][SIZE]);
bool fillSudoku(int grid[SIZE][SIZE]);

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

    printf("Elementary, my dear Watson!\n");
    printf("The esteemed Sudoku puzzle:\n");
    printGrid(grid);
    
    if (solveSudoku(grid)) {
        printf("Magnificent! The Sudoku puzzle is solved:\n");
        printGrid(grid);
    } else {
        printf("Alas! The puzzle appears to be unsolvable.\n");
    }

    return 0;
}

void printGrid(int grid[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
}

bool findEmptyLocation(int grid[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (grid[*row][*col] == 0) {
                return true;
            }
        }
    }
    return false;
}

bool isSafe(int grid[SIZE][SIZE], int row, int col, int num) {
    for (int x = 0; x < SIZE; x++) {
        if (grid[row][x] == num || grid[x][col] == num) {
            return false;
        }
    }
    
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (grid[r + startRow][c + startCol] == num) {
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