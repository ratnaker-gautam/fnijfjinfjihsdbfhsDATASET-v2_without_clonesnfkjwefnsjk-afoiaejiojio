//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 9
#define COLS 9

void print_sudoku(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int board[ROWS][COLS], int row, int col, int num) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        if (board[i][col] == num)
            return 0;
    }
    for (i = 0; i < COLS; i++) {
        if (board[row][i] == num)
            return 0;
    }
    int start_row = (row / 3) * 3;
    int start_col = (col / 3) * 3;
    for (i = start_row; i < start_row + 3; i++) {
        for (j = start_col; j < start_col + 3; j++) {
            if (board[i][j] == num)
                return 0;
        }
    }
    return 1;
}

int solve_sudoku(int board[ROWS][COLS]) {
    int i, j, k, l;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 0) {
                for (k = 1; k <= 9; k++) {
                    if (is_valid(board, i, j, k)) {
                        board[i][j] = k;
                        if (solve_sudoku(board))
                            return 1;
                        board[i][j] = 0;
                    }
                }
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int board[ROWS][COLS];
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 10;
        }
    }
    printf("Initial board:\n");
    print_sudoku(board);
    if (solve_sudoku(board)) {
        printf("Solution:\n");
        print_sudoku(board);
    } else {
        printf("No solution found.\n");
    }
    return 0;
}