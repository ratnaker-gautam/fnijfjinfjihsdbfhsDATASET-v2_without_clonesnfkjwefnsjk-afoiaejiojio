//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9

void print_sudoku(int grid[SIZE][SIZE]) {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int grid[SIZE][SIZE], int row, int col, int num) {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        if (grid[row][i] == num || grid[i][col] == num) {
            return 0;
        }
    }

    int sub_row = (row / 3) * 3;
    int sub_col = (col / 3) * 3;

    for (i = sub_row; i < sub_row + 3; i++) {
        for (j = sub_col; j < sub_col + 3; j++) {
            if (grid[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

int solve_sudoku(int grid[SIZE][SIZE]) {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 0) {
                int num = 1;

                while (!is_valid(grid, i, j, num)) {
                    num++;
                }

                grid[i][j] = num;

                if (!solve_sudoku(grid)) {
                    grid[i][j] = 0;
                    return 0;
                }
            }
        }
    }

    return 1;
}

int main() {
    int grid[SIZE][SIZE];
    int i, j;

    srand(time(0));

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 9 + 1;
        }
    }

    printf("Initial Sudoku:\n");
    print_sudoku(grid);

    if (solve_sudoku(grid)) {
        printf("\n\nSolution:\n");
        print_sudoku(grid);
    } else {
        printf("\nNo solution found.\n");
    }

    return 0;
}