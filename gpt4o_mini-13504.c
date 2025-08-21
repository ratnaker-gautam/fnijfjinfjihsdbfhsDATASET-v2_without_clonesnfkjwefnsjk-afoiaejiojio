//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: futuristic
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define N 9

// Function prototypes
void printGrid(int grid[N][N]);
bool isSafe(int grid[N][N], int row, int col, int num);
bool findEmpty(int grid[N][N], int *row, int *col);
bool solveSudoku(int grid[N][N]);

// Function to print the Sudoku grid
void printGrid(int grid[N][N]) {
    printf(" ┌─────────┬─────────┬─────────┐\n");
    for (int row = 0; row < N; row++) {
        printf(" │ ");
        for (int col = 0; col < N; col++) {
            printf("%d ", grid[row][col]);
            if ((col + 1) % 3 == 0 && col < N - 1) {
                printf("│ ");
            }
        }
        printf(" │\n");
        if ((row + 1) % 3 == 0 && row < N - 1) {
            printf(" ├─────────┼─────────┼─────────┤\n");
        }
    }
    printf(" └─────────┴─────────┴─────────┘\n");
}

// Function to check if it's safe to place a number in the cell
bool isSafe(int grid[N][N], int row, int col, int num) {
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num) return false;
        if (grid[x][col] == num) return false;
        if (grid[3 * (row / 3) + x / 3][3 * (col / 3) + x % 3] == num) return false;
    }
    return true;
}

// Function to find an empty cell in the grid
bool findEmpty(int grid[N][N], int *row, int *col) {
    for (*row = 0; *row < N; (*row)++) {
        for (*col = 0; *col < N; (*col)++) {
            if (grid[*row][*col] == 0) return true;
        }
    }
    return false;
}

// Function to solve the Sudoku puzzle
bool solveSudoku(int grid[N][N]) {
    int row, col;

    if (!findEmpty(grid, &row, &col)) return true; // Puzzle solved

    for (int num = 1; num <= N; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;

            if (solveSudoku(grid)) return true; // Recur

            grid[row][col] = 0; // Backtrack
        }
    }

    return false; // Trigger backtracking
}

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

    printf("Initial Sudoku Grid:\n");
    printGrid(grid);

    if (solveSudoku(grid)) {
        printf("\nSolved Sudoku Grid:\n");
        printGrid(grid);
    } else {
        printf("\nNo solution exists.\n");
    }

    return 0;
}