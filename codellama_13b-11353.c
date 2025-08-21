//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define N 9
#define MAX_ITER 100

typedef struct {
    int grid[N][N];
    int n_cells_filled;
} sudoku_grid;

int is_safe(int row, int col, int num, sudoku_grid *grid) {
    for (int i = 0; i < N; i++) {
        if (grid->grid[row][i] == num || grid->grid[i][col] == num) {
            return 0;
        }
    }

    int row_start = (row / 3) * 3;
    int col_start = (col / 3) * 3;

    for (int i = row_start; i < row_start + 3; i++) {
        for (int j = col_start; j < col_start + 3; j++) {
            if (grid->grid[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

int solve_sudoku(sudoku_grid *grid) {
    int row, col;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid->grid[i][j] == 0) {
                row = i;
                col = j;
                break;
            }
        }
    }

    for (int num = 1; num <= N; num++) {
        if (is_safe(row, col, num, grid)) {
            grid->grid[row][col] = num;
            grid->n_cells_filled++;

            if (grid->n_cells_filled == N * N) {
                return 1;
            }

            if (solve_sudoku(grid)) {
                return 1;
            } else {
                grid->grid[row][col] = 0;
                grid->n_cells_filled--;
            }
        }
    }

    return 0;
}

int main() {
    sudoku_grid grid = {
        .grid = {
            {3, 0, 6, 5, 0, 8, 4, 0, 0},
            {5, 2, 0, 0, 0, 0, 0, 0, 0},
            {0, 8, 7, 0, 0, 0, 0, 3, 1},
            {0, 0, 3, 0, 1, 0, 0, 8, 0},
            {9, 0, 0, 8, 6, 3, 0, 0, 5},
            {0, 5, 0, 0, 9, 0, 6, 0, 0},
            {1, 3, 0, 0, 0, 0, 2, 5, 0},
            {0, 0, 0, 0, 0, 0, 0, 7, 4},
            {0, 0, 5, 2, 0, 6, 3, 0, 0}
        },
        .n_cells_filled = 0
    };

    if (solve_sudoku(&grid)) {
        printf("Solution found:\n");
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                printf("%d ", grid.grid[i][j]);
            }
            printf("\n");
        }
    } else {
        printf("No solution found.\n");
    }

    return 0;
}