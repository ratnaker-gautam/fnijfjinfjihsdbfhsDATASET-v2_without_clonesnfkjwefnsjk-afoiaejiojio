//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 9

void print_board(int board[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int board[MAX_SIZE][MAX_SIZE], int row, int col, int num) {
    // Check row
    for (int i = 0; i < MAX_SIZE; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }

    // Check column
    for (int i = 0; i < MAX_SIZE; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }

    // Check 3x3 box
    int box_row = (row / 3) * 3;
    int box_col = (col / 3) * 3;
    for (int i = box_row; i < box_row + 3; i++) {
        for (int j = box_col; j < box_col + 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

void fill_board(int board[MAX_SIZE][MAX_SIZE], int row, int col) {
    if (row == MAX_SIZE) {
        return;
    }

    if (col == MAX_SIZE) {
        row++;
        col = 0;
    }

    if (board[row][col] == 0) {
        for (int num = 1; num <= MAX_SIZE; num++) {
            if (is_valid(board, row, col, num)) {
                board[row][col] = num;
                fill_board(board, row, col + 1);
            }
        }
        board[row][col] = 0;
    } else {
        fill_board(board, row, col + 1);
    }
}

void solve_sudoku(int board[MAX_SIZE][MAX_SIZE]) {
    fill_board(board, 0, 0);
}

int main() {
    int board[MAX_SIZE][MAX_SIZE] = {{0, 0, 0, 0, 0, 0, 0, 0, 0},
                                      {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                      {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                      {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                      {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                      {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                      {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                      {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                      {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    solve_sudoku(board);
    print_board(board);

    return 0;
}