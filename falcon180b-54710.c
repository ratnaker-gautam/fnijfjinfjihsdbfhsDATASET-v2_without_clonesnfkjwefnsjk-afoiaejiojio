//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 9
#define M 9
#define MAX_NUM 9

void init_board(int board[N][M]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board(int board[N][M]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int board[N][M], int row, int col, int num) {
    int i, j;
    for (i = 0; i < N; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }
    for (i = 0; i < M; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }
    int sub_row = (row / 3) * 3;
    int sub_col = (col / 3) * 3;
    for (i = sub_row; i < sub_row + 3; i++) {
        for (j = sub_col; j < sub_col + 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

void sudoku_solver(int board[N][M]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            if (board[i][j] == 0) {
                int num = 1;
                while (!is_valid(board, i, j, num)) {
                    num++;
                }
                board[i][j] = num;
            }
        }
    }
}

int main() {
    int board[N][M];
    init_board(board);
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            scanf("%d", &board[i][j]);
        }
    }
    sudoku_solver(board);
    print_board(board);
    return 0;
}