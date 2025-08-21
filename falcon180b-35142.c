//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9

typedef struct {
    int row;
    int col;
    int val;
} Cell;

void print_grid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int grid[SIZE][SIZE], int row, int col, int val) {
    for (int i = 0; i < SIZE; i++) {
        if (grid[row][i] == val || grid[i][col] == val)
            return 0;
    }

    int sub_row = (row / 3) * 3;
    int sub_col = (col / 3) * 3;

    for (int i = sub_row; i < sub_row + 3; i++) {
        for (int j = sub_col; j < sub_col + 3; j++) {
            if (grid[i][j] == val)
                return 0;
        }
    }

    return 1;
}

int solve_sudoku(int grid[SIZE][SIZE]) {
    int empty_row, empty_col;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 0) {
                empty_row = i;
                empty_col = j;
                break;
            }
        }
    }

    while (1) {
        int val = 1;
        while (!is_valid(grid, empty_row, empty_col, val))
            val++;

        grid[empty_row][empty_col] = val;

        if (empty_row == SIZE - 1 && empty_col == SIZE - 1)
            return 1;

        empty_row = (empty_row + 1) % SIZE;
        empty_col = (empty_col + 1) % SIZE;
    }
}

int main() {
    srand(time(0));

    int grid[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % SIZE + 1;
        }
    }

    print_grid(grid);

    solve_sudoku(grid);

    print_grid(grid);

    return 0;
}