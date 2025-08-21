//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define N 9
#define BLOCK_SIZE 3

bool validMove(int board[N][N], int row, int col, int num) {
    int boxRow = row - row % BLOCK_SIZE, boxCol = col - col % BLOCK_SIZE;
    for (int i = 0; i < N; ++i)
        if (board[i][col] == num || board[row][i] == num)
            return false;
    for (int i = boxRow, j = boxCol; i < boxRow + BLOCK_SIZE && j < boxCol + BLOCK_SIZE; ++i, ++j)
        if (board[i][j] == num)
            return false;
    return true;
}

void printBoard(int board[N][N]) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j)
            printf(j == 0 ? "%d " : "%d  ", board[i][j]);
        printf("\n");
    }
}

bool solveSudoku(int board[N][N]) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (board[i][j] == 0) {
                for (int num = 1; num <= N; ++num) {
                    if (validMove(board, i, j, num)) {
                        board[i][j] = num;
                        if (solveSudoku(board))
                            return true;
                        board[i][j] = 0;
                    }
                }
                return false;
            }
        }
    }
    return true;
}

int main() {
    int board[N][N] = {
        {3, 0, 6, 5, 0, 8, 4, 0, 0},
        {5, 2, 0, 0, 0, 0, 0, 0, 0},
        {0, 8, 7, 0, 0, 0, 0, 3, 1},
        {0, 0, 3, 0, 1, 0, 0, 8, 0},
        {9, 0, 0, 8, 6, 3, 0, 0, 5},
        {0, 5, 0, 0, 9, 0, 6, 0, 0},
        {1, 3, 0, 0, 0, 0, 2, 5, 0},
        {0, 0, 0, 0, 0, 0, 0, 7, 4},
        {0, 0, 5, 2, 0, 6, 3, 0, 0}
    };
    printBoard(board);
    solveSudoku(board);
    printf("\nSolved Sudoku:\n");
    printBoard(board);
    return 0;
}