//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 9
#define EMPTY 0

// Function to check if a given row is valid
bool is_row_valid(int grid[N][N], int row) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (grid[row][i] == grid[row][j] && i != j) {
                return false;
            }
        }
    }
    return true;
}

// Function to check if a given column is valid
bool is_col_valid(int grid[N][N], int col) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (grid[i][col] == grid[j][col] && i != j) {
                return false;
            }
        }
    }
    return true;
}

// Function to check if a given 3x3 block is valid
bool is_block_valid(int grid[N][N], int row, int col) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (grid[row + i / 3][col + j / 3] == grid[row + i / 3][col + j / 3] && i != j) {
                return false;
            }
        }
    }
    return true;
}

// Function to check if the grid is valid
bool is_grid_valid(int grid[N][N]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (grid[i][j] != EMPTY && (is_row_valid(grid, i) || is_col_valid(grid, j) || is_block_valid(grid, i, j))) {
                return false;
            }
        }
    }
    return true;
}

// Function to print the grid
void print_grid(int grid[N][N]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to solve the grid using backtracking
bool solve(int grid[N][N]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (grid[i][j] == EMPTY) {
                for (int k = 1; k <= N; k++) {
                    grid[i][j] = k;
                    if (is_grid_valid(grid) && solve(grid)) {
                        return true;
                    }
                    grid[i][j] = EMPTY;
                }
                return false;
            }
        }
    }
    return true;
}

// Driver code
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

    solve(grid);

    print_grid(grid);

    return 0;
}