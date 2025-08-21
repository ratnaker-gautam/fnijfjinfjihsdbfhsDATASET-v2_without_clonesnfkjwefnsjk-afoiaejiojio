//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 9
#define COL 9

void print_sudoku(int sudoku[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int sudoku[ROW][COL], int row, int col, int num) {
    for (int i = 0; i < ROW; i++) {
        if (sudoku[i][col] == num) {
            return 0;
        }
    }
    for (int j = 0; j < COL; j++) {
        if (sudoku[row][j] == num) {
            return 0;
        }
    }
    int box_row = row / 3 * 3;
    int box_col = col / 3 * 3;
    for (int i = box_row; i < box_row + 3; i++) {
        for (int j = box_col; j < box_col + 3; j++) {
            if (sudoku[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

int backtrack(int sudoku[ROW][COL], int row, int col) {
    if (row == ROW - 1 && col == COL - 1) {
        return 1;
    }
    if (col == COL - 1) {
        return backtrack(sudoku, row + 1, 0);
    }
    if (row == ROW - 1) {
        return backtrack(sudoku, 0, col + 1);
    }
    int num = 1;
    while (num <= 9) {
        if (is_valid(sudoku, row, col, num)) {
            sudoku[row][col] = num;
            if (backtrack(sudoku, row, col + 1)) {
                return 1;
            }
        }
        num++;
    }
    return 0;
}

int main() {
    int sudoku[ROW][COL];
    srand(time(NULL));
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            sudoku[i][j] = rand() % 9 + 1;
        }
    }
    int row = 0;
    int col = 0;
    while (row < ROW && col < COL) {
        if (sudoku[row][col] == 0) {
            row++;
            col = 0;
        } else {
            col++;
        }
    }
    while (backtrack(sudoku, row, col) == 0) {
        row = 0;
        col = 0;
        while (row < ROW && col < COL) {
            if (sudoku[row][col] == 0) {
                row++;
                col = 0;
            } else {
                col++;
            }
        }
    }
    print_sudoku(sudoku);
    return 0;
}