//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SUDOKU_SIZE 9

void print_sudoku(int sudoku[MAX_SUDOKU_SIZE][MAX_SUDOKU_SIZE]) {
    for (int i = 0; i < MAX_SUDOKU_SIZE; i++) {
        for (int j = 0; j < MAX_SUDOKU_SIZE; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
}

int is_unique_row(int sudoku[MAX_SUDOKU_SIZE][MAX_SUDOKU_SIZE], int row) {
    int row_values[MAX_SUDOKU_SIZE] = {0};
    for (int i = 0; i < MAX_SUDOKU_SIZE; i++) {
        if (sudoku[row][i] != 0) {
            row_values[sudoku[row][i] - 1]++;
        }
    }
    for (int i = 0; i < MAX_SUDOKU_SIZE; i++) {
        if (row_values[i] > 1) {
            return 0;
        }
    }
    return 1;
}

int is_unique_col(int sudoku[MAX_SUDOKU_SIZE][MAX_SUDOKU_SIZE], int col) {
    int col_values[MAX_SUDOKU_SIZE] = {0};
    for (int i = 0; i < MAX_SUDOKU_SIZE; i++) {
        if (sudoku[i][col] != 0) {
            col_values[sudoku[i][col] - 1]++;
        }
    }
    for (int i = 0; i < MAX_SUDOKU_SIZE; i++) {
        if (col_values[i] > 1) {
            return 0;
        }
    }
    return 1;
}

int is_unique_subgrid(int sudoku[MAX_SUDOKU_SIZE][MAX_SUDOKU_SIZE], int row, int col) {
    int subgrid_values[MAX_SUDOKU_SIZE] = {0};
    for (int i = 0; i < MAX_SUDOKU_SIZE; i++) {
        for (int j = 0; j < MAX_SUDOKU_SIZE; j++) {
            if (sudoku[i + row][j + col] != 0) {
                subgrid_values[sudoku[i + row][j + col] - 1]++;
            }
        }
    }
    for (int i = 0; i < MAX_SUDOKU_SIZE; i++) {
        if (subgrid_values[i] > 1) {
            return 0;
        }
    }
    return 1;
}

int solve_sudoku(int sudoku[MAX_SUDOKU_SIZE][MAX_SUDOKU_SIZE]) {
    for (int row = 0; row < MAX_SUDOKU_SIZE; row++) {
        for (int col = 0; col < MAX_SUDOKU_SIZE; col++) {
            if (sudoku[row][col] == 0) {
                for (int num = 1; num <= MAX_SUDOKU_SIZE; num++) {
                    if (is_unique_row(sudoku, row) && is_unique_col(sudoku, col) && is_unique_subgrid(sudoku, row - row % 3, col - col % 3)) {
                        sudoku[row][col] = num;
                        if (solve_sudoku(sudoku)) {
                            return 1;
                        }
                        sudoku[row][col] = 0;
                    }
                }
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int sudoku[MAX_SUDOKU_SIZE][MAX_SUDOKU_SIZE] = {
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
    print_sudoku(sudoku);
    if (solve_sudoku(sudoku)) {
        printf("Sudoku solved successfully!\n");
        print_sudoku(sudoku);
    } else {
        printf("Sudoku cannot be solved!\n");
    }
    return 0;
}