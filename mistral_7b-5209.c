//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: beginner-friendly
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define SIZE 9

bool is_valid(int grid[SIZE][SIZE], int row, int col, int num) {
    for (int i = 0; i < SIZE; i++) {
        if (grid[row][i] == num || grid[i][col] == num)
            return false;
    }

    int box_row = row - row % 3, box_col = col - col % 3;
    for (int i = box_row; i < box_row + 3; i++) {
        for (int j = box_col; j < box_col + 3; j++) {
            if (grid[i][j] == num)
                return false;
        }
    }
    return true;
}

bool sudoku_solver(int grid[SIZE][SIZE], int row, int col) {
    if (col == SIZE)
        return sudoku_solver(grid, row + 1, 0);

    if (grid[row][col] != 0)
        return sudoku_solver(grid, row, col + 1);

    for (int num = 1; num <= SIZE; num++) {
        if (is_valid(grid, row, col, num)) {
            grid[row][col] = num;
            if (sudoku_solver(grid, row, col + 1))
                return true;
            grid[row][col] = 0;
        }
    }

    return false;
}

void print_sudoku(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (j % 3 == 0 && j < SIZE - 1)
                printf("|");
            printf("%d ", grid[i][j]);
        }
        printf("\n");
        if (i % 3 == 0 && i < SIZE - 1)
            printf("---+------------------\n");
    }
}

int main() {
    int grid[SIZE][SIZE] = {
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

    if (sudoku_solver(grid, 0, 0))
        print_sudoku(grid);
    else
        printf("No solution exists.\n");

    return 0;
}