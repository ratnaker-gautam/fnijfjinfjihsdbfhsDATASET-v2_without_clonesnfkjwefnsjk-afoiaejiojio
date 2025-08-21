//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: mathematical
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#define SIZE 9

typedef struct {
    int value;
    bool is_filled;
} cell;

void print_sudoku(cell sudoku[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", sudoku[i][j].value);
            if (j % 3 == SIZE % 3) printf(" | ");
        }
        printf("\n");
        if (i % 3 == SIZE % 3) printf("----+-------------------\n");
    }
}

bool is_valid(cell sudoku[SIZE][SIZE], int row, int col, int num) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (sudoku[row][i].value == num || sudoku[i][col].value == num) {
            return false;
        }
    }

    int box_row = row - row % 3;
    int box_col = col - col % 3;

    for (i = box_row; i < box_row + 3; i++) {
        for (int j = box_col; j < box_col + 3; j++) {
            if (sudoku[i][j].value == num) {
                return false;
            }
        }
    }

    return true;
}

bool solve_sudoku(cell sudoku[SIZE][SIZE], int row, int col) {
    if (row == SIZE) {
        return true;
    }

    if (col == SIZE) {
        return solve_sudoku(sudoku, row + 1, 0);
    }

    if (sudoku[row][col].is_filled) {
        return solve_sudoku(sudoku, row, col + 1);
    }

    for (int num = 1; num <= SIZE; num++) {
        if (is_valid(sudoku, row, col, num)) {
            sudoku[row][col].value = num;
            if (solve_sudoku(sudoku, row, col + 1)) {
                return true;
            }
            sudoku[row][col].value = 0;
        }
    }

    return false;
}

int main() {
    cell sudoku[SIZE][SIZE];

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            sudoku[i][j].is_filled = false;
        }
    }

    // Input the Sudoku puzzle
    // ...

    if (solve_sudoku(sudoku, 0, 0)) {
        print_sudoku(sudoku);
    } else {
        printf("No solution exists.\n");
    }

    return 0;
}