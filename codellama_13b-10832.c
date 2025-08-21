//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: beginner-friendly
/*
 * Sudoku Solver
 *
 * This program solves Sudoku puzzles using a backtracking algorithm.
 * It takes a 9x9 matrix as input, and outputs a solution or
 * indicates that no solution exists.
 */

#include <stdio.h>

#define N 9

// Function to check if a value can be placed in a given cell
int is_valid(int grid[N][N], int row, int col, int val) {
    // Check row
    for (int i = 0; i < N; i++) {
        if (grid[row][i] == val) {
            return 0;
        }
    }

    // Check column
    for (int i = 0; i < N; i++) {
        if (grid[i][col] == val) {
            return 0;
        }
    }

    // Check 3x3 sub-grid
    int row_start = (row / 3) * 3;
    int col_start = (col / 3) * 3;
    for (int i = row_start; i < row_start + 3; i++) {
        for (int j = col_start; j < col_start + 3; j++) {
            if (grid[i][j] == val) {
                return 0;
            }
        }
    }

    return 1;
}

// Function to solve the Sudoku puzzle
void solve(int grid[N][N]) {
    // Find the first empty cell
    int row, col;
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == 0) {
                break;
            }
        }
        if (col == N) {
            break;
        }
    }

    // If no empty cell found, then the puzzle is solved
    if (row == N) {
        print_grid(grid);
        return;
    }

    // Try all possible values for the empty cell
    for (int val = 1; val <= N; val++) {
        if (is_valid(grid, row, col, val)) {
            grid[row][col] = val;
            solve(grid);
            grid[row][col] = 0;
        }
    }
}

// Function to print the Sudoku grid
void print_grid(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
            if (j == 2 || j == 5 || j == 8) {
                printf("| ");
            }
        }
        printf("\n");
        if (i == 2 || i == 5 || i == 8) {
            printf("---------------------\n");
        }
    }
}

int main() {
    int grid[N][N] = {
        {3, 0, 6, 5, 0, 8, 4, 0, 0},
        {5, 2, 0, 0, 0, 0, 0, 0, 0},
        {0, 8, 7, 0, 0, 0, 0, 3, 1},
        {0, 0, 3, 0, 1, 0, 0, 8, 0},
        {9, 0, 0, 8, 6, 3, 0, 0, 5},
        {0, 5, 0, 0, 9, 0, 6, 0, 0},
        {1, 3, 0, 0, 0, 0, 2, 5, 0},
        {0, 0, 0, 0, 0, 0, 0, 7, 4},
        {0, 0, 5, 2, 0, 6, 3, 0, 0}
    };

    solve(grid);

    return 0;
}