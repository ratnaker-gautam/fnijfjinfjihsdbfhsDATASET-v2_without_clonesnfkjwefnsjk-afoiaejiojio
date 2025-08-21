//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: dynamic
#include <stdio.h>

void print_sudoku(int sudoku[][9]) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (sudoku[i][j] == 0)
                printf(" ");
            else
                printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
}

void solve_sudoku(int sudoku[][9]) {
    int row, col;
    int candidate;
    int i, j, k;

    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (sudoku[i][j] == 0) {
                for (candidate = 1; candidate <= 9; candidate++) {
                    if (is_valid(sudoku, i, j, candidate)) {
                        sudoku[i][j] = candidate;
                        solve_sudoku(sudoku);
                        if (is_solved(sudoku)) {
                            return;
                        }
                        sudoku[i][j] = 0;
                    }
                }
                return;
            }
        }
    }
}

int is_valid(int sudoku[][9], int row, int col, int candidate) {
    int i, j;
    for (i = 0; i < 9; i++) {
        if (sudoku[row][i] == candidate)
            return 0;
        if (sudoku[i][col] == candidate)
            return 0;
    }
    for (j = 0; j < 3; j++) {
        if (sudoku[row / 3 * 3 + j][col / 3 * 3 + j] == candidate)
            return 0;
    }
    for (j = 0; j < 3; j++) {
        if (sudoku[row / 3 * 3 + j][col / 3 * 3 + 3 + j] == candidate)
            return 0;
    }
    for (j = 0; j < 3; j++) {
        if (sudoku[row / 3 * 3 + 3 + j][col / 3 * 3 + j] == candidate)
            return 0;
    }
    for (j = 0; j < 3; j++) {
        if (sudoku[row / 3 * 3 + 3 + j][col / 3 * 3 + 3 + j] == candidate)
            return 0;
    }
    return 1;
}

int is_solved(int sudoku[][9]) {
    int i, j;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (sudoku[i][j] == 0)
                return 0;
        }
    }
    return 1;
}

int main() {
    int sudoku[][9] = {{0, 0, 0, 0, 0, 0, 0, 0, 0},
                         {0, 0, 0, 0, 0, 0, 0, 0, 0},
                         {0, 0, 0, 0, 0, 0, 0, 0, 0},
                         {0, 0, 0, 0, 0, 0, 0, 0, 0},
                         {0, 0, 0, 0, 0, 0, 0, 0, 0},
                         {0, 0, 0, 0, 0, 0, 0, 0, 0},
                         {0, 0, 0, 0, 0, 0, 0, 0, 0},
                         {0, 0, 0, 0, 0, 0, 0, 0, 0},
                         {0, 0, 0, 0, 0, 0, 0, 0, 0}};
    print_sudoku(sudoku);
    solve_sudoku(sudoku);
    print_sudoku(sudoku);
    return 0;
}