//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9

void print_sudoku(int sudoku[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
}

int is_valid_row(int sudoku[SIZE][SIZE], int row, int num) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (sudoku[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

int is_valid_col(int sudoku[SIZE][SIZE], int col, int num) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (sudoku[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

int is_valid_box(int sudoku[SIZE][SIZE], int row, int col, int num) {
    int start_row = row - row % 3;
    int start_col = col - col % 3;
    int i, j;
    for (i = start_row; i < start_row + 3; i++) {
        for (j = start_col; j < start_col + 3; j++) {
            if (sudoku[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

int is_valid(int sudoku[SIZE][SIZE], int row, int col, int num) {
    return is_valid_row(sudoku, row, num) && is_valid_col(sudoku, col, num) && is_valid_box(sudoku, row, col, num);
}

void fill_sudoku(int sudoku[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            sudoku[i][j] = 0;
        }
    }
}

int main() {
    srand(time(NULL));
    int sudoku[SIZE][SIZE];
    fill_sudoku(sudoku);
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (sudoku[i][j] == 0) {
                int num = rand() % 9 + 1;
                while (!is_valid(sudoku, i, j, num)) {
                    num = rand() % 9 + 1;
                }
                sudoku[i][j] = num;
            }
        }
    }
    print_sudoku(sudoku);
    return 0;
}