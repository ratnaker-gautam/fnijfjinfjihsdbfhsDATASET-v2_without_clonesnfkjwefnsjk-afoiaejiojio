//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: visionary
#include <stdio.h>
#include <stdbool.h>

#define N 9

void printGrid(int grid[N][N]);
bool findEmptyCell(int grid[N][N], int *row, int *col);
bool isSafe(int grid[N][N], int row, int col, int num);
bool solveSudoku(int grid[N][N]);
void initializeGrid(int grid[N][N]);

int main() {
    int grid[N][N];

    initializeGrid(grid);
    printf("Sudoku Puzzle to Solve:\n");
    printGrid(grid);
    
    if (solveSudoku(grid)) {
        printf("\nSolved Sudoku Puzzle:\n");
        printGrid(grid);
    } else {
        printf("No solution exists!\n");
    }
    return 0;
}

void initializeGrid(int grid[N][N]) {
    // Initialize the grid with a sample Sudoku puzzle (0 indicates empty cells)
    int sample[N][N] = {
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
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            grid[i][j] = sample[i][j];
}

void printGrid(int grid[N][N]) {
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            printf("%d ", grid[r][d]);
        }
        printf("\n");
    }
}

bool findEmptyCell(int grid[N][N], int *row, int *col) {
    for (*row = 0; *row < N; (*row)++) {
        for (*col = 0; *col < N; (*col)++) {
            if (grid[*row][*col] == 0) {
                return true; // Found an empty cell
            }
        }
    }
    return false; // No empty cell found
}

bool isSafe(int grid[N][N], int row, int col, int num) {
    // Check if num is in the current row
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num) return false;
    }

    // Check if num is in the current column
    for (int x = 0; x < N; x++) {
        if (grid[x][col] == num) return false;
    }

    // Check if num is in the current 3x3 box
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) return false;
        }
    }
    return true;
}

bool solveSudoku(int grid[N][N]) {
    int row, col;

    if (!findEmptyCell(grid, &row, &col)) {
        return true; // Success! Puzzle solved
    }

    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;

            if (solveSudoku(grid)) {
                return true; // Recursion successful!
            }

            grid[row][col] = 0; // Backtrack
        }
    }

    return false; // Triggers backtrack
}