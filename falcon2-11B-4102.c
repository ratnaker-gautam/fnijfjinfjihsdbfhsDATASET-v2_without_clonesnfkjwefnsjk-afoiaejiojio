//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: happy
#include <stdio.h>

void print_grid(int grid[9][9], int row, int col) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int grid[9][9], int row, int col, int num) {
    for (int i = 0; i < 9; i++) {
        if (grid[row][i] == num) {
            return 0;
        }
        if (grid[i][col] == num) {
            return 0;
        }
        if (grid[3 * (row / 3) + i / 3][3 * (col / 3) + i % 3] == num) {
            return 0;
        }
    }
    return 1;
}

int solve_sudoku(int grid[9][9]) {
    int row, col;
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            if (grid[row][col] == 0) {
                for (int num = 1; num < 10; num++) {
                    if (is_valid(grid, row, col, num)) {
                        grid[row][col] = num;
                        if (solve_sudoku(grid)) {
                            return 1;
                        }
                        grid[row][col] = 0;
                    }
                }
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int grid[9][9] = {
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

    printf("Initial Grid:\n");
    print_grid(grid, 0, 0);

    solve_sudoku(grid);

    printf("\nSolved Grid:\n");
    print_grid(grid, 0, 0);

    return 0;
}