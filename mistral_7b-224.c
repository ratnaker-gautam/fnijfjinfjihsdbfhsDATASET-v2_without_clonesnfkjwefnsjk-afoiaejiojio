//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define N 9
#define SZ (N * N)

void print_sudoku(int board[N][N]) {
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%2d ", board[i][j]);
            if (j == N - 1) {
                printf("\n");
            }
        }
    }
}

bool is_valid(int board[N][N], int row, int col, int num) {
    int i, j;

    for (i = 0; i < N; i++) {
        if (board[row][i] == num) {
            return false;
        }
    }

    for (i = 0; i < N; i++) {
        if (board[i][col] == num) {
            return false;
        }
    }

    int box_row = row - row % 3;
    int box_col = col - col % 3;

    for (i = box_row; i < box_row + 3; i++) {
        for (j = box_col; j < box_col + 3; j++) {
            if (board[i][j] == num) {
                return false;
            }
        }
    }

    return true;
}

bool solve_sudoku(int board[N][N], int row, int col) {
    if (row > N || col > N) {
        return true;
    }

    if (board[row][col] != 0) {
        return solve_sudoku(board, row, col + 1);
    }

    for (int num = 1; num <= N; num++) {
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
    int board[N][N] = { 0 };
    int i, j;

    srand(time(NULL));

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (rand() % 10 > 3) {
                board[i][j] = rand() % (N + 1);
            }
        }
    }

    solve_sudoku(board, 0, 0);

    print_sudoku(board);

    return 0;
}