//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define TRUE 1
#define FALSE 0

typedef struct {
    int row;
    int col;
} cell;

void print_sudoku(int sudoku[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
}

void generate_sudoku(int sudoku[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            sudoku[i][j] = rand() % 9 + 1;
        }
    }
}

int is_valid(int sudoku[SIZE][SIZE], int row, int col, int num) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        if (sudoku[row][i] == num || sudoku[i][col] == num) {
            return FALSE;
        }
    }
    int sub_row = (row / 3) * 3;
    int sub_col = (col / 3) * 3;
    for (i = sub_row; i < sub_row + 3; i++) {
        for (j = sub_col; j < sub_col + 3; j++) {
            if (sudoku[i][j] == num) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

int backtrack(int sudoku[SIZE][SIZE], int row, int col) {
    if (col == SIZE - 1) {
        col = 0;
        row++;
    }
    if (row == SIZE - 1) {
        return TRUE;
    }
    int num = 0;
    while (num <= 9) {
        if (is_valid(sudoku, row, col, num)) {
            sudoku[row][col] = num;
            if (backtrack(sudoku, row, col + 1)) {
                return TRUE;
            }
        }
        num++;
    }
    sudoku[row][col] = 0;
    return FALSE;
}

int main(void) {
    srand(time(NULL));
    int sudoku[SIZE][SIZE];
    generate_sudoku(sudoku);
    printf("Original Sudoku:\n");
    print_sudoku(sudoku);
    backtrack(sudoku, 0, 0);
    printf("\nSolved Sudoku:\n");
    print_sudoku(sudoku);
    return 0;
}