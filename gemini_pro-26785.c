//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 9

int grid[N][N];

int is_safe(int row, int col, int num) {
    for (int i = 0; i < N; i++) {
        if (grid[row][i] == num || grid[i][col] == num) {
            return 0;
        }
    }

    int box_row = row / 3;
    int box_col = col / 3;

    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (grid[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

int solve_sudoku() {
    int row, col;

    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == 0) {
                for (int num = 1; num <= N; num++) {
                    if (is_safe(row, col, num)) {
                        grid[row][col] = num;

                        if (solve_sudoku()) {
                            return 1;
                        } else {
                            grid[row][col] = 0;
                        }
                    }
                }

                return 0;
            }
        }
    }

    return 1;
}

void print_sudoku() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }

        printf("\n");
    }
}

int main() {
    memset(grid, 0, sizeof(grid));

    grid[0][0] = 5;
    grid[0][1] = 3;
    grid[0][4] = 7;
    grid[1][0] = 6;
    grid[1][3] = 1;
    grid[1][4] = 9;
    grid[1][5] = 5;
    grid[2][1] = 9;
    grid[2][2] = 8;
    grid[2][7] = 1;
    grid[3][0] = 1;
    grid[3][2] = 6;
    grid[3][6] = 8;
    grid[3][7] = 3;
    grid[4][3] = 8;
    grid[4][5] = 3;
    grid[4][8] = 5;
    grid[5][0] = 7;
    grid[5][4] = 2;
    grid[5][8] = 6;
    grid[6][6] = 4;
    grid[6][7] = 2;
    grid[6][8] = 9;
    grid[7][3] = 5;
    grid[7][6] = 1;
    grid[8][4] = 6;
    grid[8][7] = 7;

    if (solve_sudoku()) {
        print_sudoku();
    } else {
        printf("No solution exists.\n");
    }

    return 0;
}