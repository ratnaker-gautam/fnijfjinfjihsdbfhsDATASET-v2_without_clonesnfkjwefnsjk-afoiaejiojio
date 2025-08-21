//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: recursive
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 9
#define NUM_SQUARES (SIZE * SIZE)

static bool is_valid_move(int grid[SIZE][SIZE], int row, int col, int val) {
    for (int i = 0; i < SIZE; i++) {
        if (grid[row][i] == val || grid[i][col] == val) {
            return false;
        }
    }

    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = 3 * box_row; i < 3 * box_row + 3; i++) {
        for (int j = 3 * box_col; j < 3 * box_col + 3; j++) {
            if (grid[i][j] == val) {
                return false;
            }
        }
    }

    return true;
}

static bool solve_sudoku(int grid[SIZE][SIZE], int row, int col) {
    if (row == SIZE) {
        row = 0;
        col++;
    }
    if (col == SIZE) {
        return true;
    }

    if (grid[row][col] != 0) {
        return solve_sudoku(grid, row + 1, col);
    }

    for (int val = 1; val <= SIZE; val++) {
        if (is_valid_move(grid, row, col, val)) {
            grid[row][col] = val;
            if (solve_sudoku(grid, row + 1, col)) {
                return true;
            }
            grid[row][col] = 0;
        }
    }

    return false;
}

static void print_sudoku(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main(int argc, char** argv) {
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

    if (solve_sudoku(grid, 0, 0)) {
        print_sudoku(grid);
    } else {
        printf("No solution found.\n");
    }

    return 0;
}