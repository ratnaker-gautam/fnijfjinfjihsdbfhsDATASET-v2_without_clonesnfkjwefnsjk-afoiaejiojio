//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_SIZE 9

typedef struct {
    int board[MAX_SIZE][MAX_SIZE];
    bool solved;
} sudoku;

void print_board(sudoku board) {
    printf(" 1 2 3\n 4 5 6\n 7 8 9 \n");
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            printf("%d ", board.board[i][j]);
        }
        printf("\n");
    }
}

bool is_valid(sudoku board, int row, int col, int num) {
    for (int i = 0; i < MAX_SIZE; i++) {
        if (board.board[row][i] == num || board.board[i][col] == num) {
            return false;
        }
    }

    int start_row = row - row % 3;
    int start_col = col - col % 3;

    for (int i = start_row; i < start_row + 3; i++) {
        for (int j = start_col; j < start_col + 3; j++) {
            if (board.board[i][j] == num) {
                return false;
            }
        }
    }

    return true;
}

bool solve_sudoku(sudoku board) {
    if (board.solved) {
        return true;
    }

    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (board.board[i][j] == 0) {
                for (int num = 1; num < 10; num++) {
                    if (is_valid(board, i, j, num)) {
                        board.board[i][j] = num;

                        if (solve_sudoku(board)) {
                            return true;
                        }

                        board.board[i][j] = 0;
                    }
                }
            }
        }
    }

    return false;
}

int main() {
    sudoku board;

    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            board.board[i][j] = 0;
        }
    }

    solve_sudoku(board);

    print_board(board);

    return 0;
}