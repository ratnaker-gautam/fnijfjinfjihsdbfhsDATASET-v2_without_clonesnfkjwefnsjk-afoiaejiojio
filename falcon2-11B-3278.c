//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: Ken Thompson
#include <stdio.h>

int main() {
    int board[9][9];
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            board[i][j] = 0;
        }
    }
    int i, j, k;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            for (k = 0; k < 9; k++) {
                if (board[i][j] == 0) {
                    for (int l = 0; l < 9; l++) {
                        if (board[i][l] == 0) {
                            board[i][l] = k + 1;
                            if (solve(board)) {
                                return 0;
                            }
                            board[i][l] = 0;
                        }
                    }
                }
            }
        }
    }
    printf("No solution found\n");
    return 0;
}

int solve(int board[9][9]) {
    int i, j, k;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (board[i][j] == 0) {
                for (k = 1; k < 10; k++) {
                    if (isValid(board, i, j, k)) {
                        board[i][j] = k;
                        if (solve(board)) {
                            return 1;
                        }
                        board[i][j] = 0;
                    }
                }
            }
        }
    }
    return 0;
}

int isValid(int board[9][9], int row, int col, int num) {
    int i, j, k;
    for (i = 0; i < 9; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }
    for (j = 0; j < 9; j++) {
        if (board[row][j] == num) {
            return 0;
        }
    }
    for (k = 0; k < 9; k++) {
        if (board[3 * (row / 3) + k / 3][3 * (col / 3) + k % 3] == num) {
            return 0;
        }
    }
    return 1;
}