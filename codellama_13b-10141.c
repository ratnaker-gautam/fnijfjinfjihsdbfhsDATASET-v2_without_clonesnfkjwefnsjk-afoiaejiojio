//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

#define N 9
#define EMPTY 0
#define BLOCK_SIZE 3

// Function to check if a given number is present in a row, column or block
int check_number(int grid[N][N], int row, int col, int num) {
    for (int i = 0; i < N; i++) {
        if (grid[row][i] == num || grid[i][col] == num) {
            return 1;
        }
    }

    int block_row = row - (row % BLOCK_SIZE);
    int block_col = col - (col % BLOCK_SIZE);

    for (int i = block_row; i < block_row + BLOCK_SIZE; i++) {
        for (int j = block_col; j < block_col + BLOCK_SIZE; j++) {
            if (grid[i][j] == num) {
                return 1;
            }
        }
    }

    return 0;
}

// Function to solve a Sudoku puzzle using backtracking
void solve_sudoku(int grid[N][N]) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            // Check if the current cell is empty
            if (grid[row][col] == EMPTY) {
                // Try all possible numbers
                for (int num = 1; num <= N; num++) {
                    if (!check_number(grid, row, col, num)) {
                        grid[row][col] = num;

                        // Recursively solve the puzzle
                        solve_sudoku(grid);

                        // If the puzzle is solved, return
                        if (is_solved(grid)) {
                            return;
                        }
                    }
                }

                // If no possible number is found, backtrack
                grid[row][col] = EMPTY;
                return;
            }
        }
    }
}

// Function to check if the puzzle is solved
int is_solved(int grid[N][N]) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            if (grid[row][col] == EMPTY) {
                return 0;
            }
        }
    }

    return 1;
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

    solve_sudoku(grid);

    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }

    return 0;
}