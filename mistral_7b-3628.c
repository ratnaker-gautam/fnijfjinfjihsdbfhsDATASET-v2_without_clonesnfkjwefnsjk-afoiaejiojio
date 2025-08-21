//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: automated
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define N 9
#define BLOCK_SIZE (N / 3)

typedef struct {
    int value;
    bool is_used;
} cell;

bool is_valid(int board[N][N], int row, int col, int num) {
    int block_row = row - row % BLOCK_SIZE;
    int block_col = col - col % BLOCK_SIZE;

    for (int i = 0; i < N; ++i) {
        if (board[row][i] == num || board[i][col] == num) {
            return false;
        }
    }

    for (int i = block_row; i < block_row + BLOCK_SIZE; ++i) {
        for (int j = block_col; j < block_col + BLOCK_SIZE; ++j) {
            if (board[i][j] == num) {
                return false;
            }
        }
    }

    return true;
}

bool solve_sudoku(int board[N][N], int row, int col) {
    if (row == N) {
        return true;
    }

    if (col == N) {
        return solve_sudoku(board, row + 1, 0);
    }

    if (board[row][col] != 0) {
        return solve_sudoku(board, row, col + 1);
    }

    for (int num = 1; num <= N; ++num) {
        if (is_valid(board, row, col, num)) {
            board[row][col] = num;
            if (solve_sudoku(board, row, col + 1)) {
                return true;
            }
            board[row][col] = 0;
        }
    }

    return false;
}

int main() {
    int board[N][N];
    int row = 0, col = 0;

    // Initialize the board with some given values
    board[0][0] = 5;
    board[0][4] = 3;
    board[1][1] = 7;
    board[1][5] = 6;
    board[2][2] = 1;
    board[3][3] = 4;

    if (solve_sudoku(board, 0, 0)) {
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
    } else {
        printf("No solution found.\n");
    }

    return 0;
}