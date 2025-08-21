//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: peaceful
#include <stdio.h>
#include <stdbool.h>

bool isSafe(int board[9][9], int row, int col, int num) {
    for (int i = 0; i < 9; i++) {
        if (board[row][i] == num || board[i][col] == num) {
            return false;
        }
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == num || board[j][col] == num) {
                return false;
            }
        }
    }
    return true;
}

bool solveSudoku(int board[9][9]) {
    bool solved = false;
    for (int row = 0; row < 9 &&!solved; row++) {
        for (int col = 0; col < 9 &&!solved; col++) {
            if (board[row][col] == 0) {
                for (int num = 1; num <= 9 &&!solved; num++) {
                    if (isSafe(board, row, col, num)) {
                        board[row][col] = num;
                        if (solveSudoku(board)) {
                            solved = true;
                        }
                        board[row][col] = 0;
                    }
                }
            }
        }
    }
    return solved;
}

int main() {
    int board[9][9] = {{0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    solveSudoku(board);

    printf("Solved Sudoku: \n");
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
    return 0;
}