//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 9
#define SIZE (N*N)
#define MAX_ITER 1000

typedef struct {
    int row;
    int col;
    int value;
} Cell;

void print_board(int board[SIZE]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", board[i*N + j]);
        }
        printf("\n");
    }
}

void generate_board(int board[SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        board[i] = rand() % 9;
    }
}

int is_safe(int board[SIZE], int row, int col, int value) {
    for (int i = 0; i < N; i++) {
        if (board[row*N + i] == value || board[i*N + col] == value) {
            return 0;
        }
    }

    int row_start = (row/3)*3;
    int col_start = (col/3)*3;
    for (int i = row_start; i < row_start + 3; i++) {
        for (int j = col_start; j < col_start + 3; j++) {
            if (board[i*N + j] == value) {
                return 0;
            }
        }
    }

    return 1;
}

int solve_sudoku(int board[SIZE]) {
    int row, col, value;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (board[i*N + j] == 0) {
                row = i;
                col = j;
                value = 1;
                while (value <= 9 && !is_safe(board, row, col, value)) {
                    value++;
                }
                if (value <= 9) {
                    board[i*N + j] = value;
                    return 1;
                }
            }
        }
    }
    return 0;
}

int main() {
    int board[SIZE];
    generate_board(board);
    print_board(board);
    solve_sudoku(board);
    print_board(board);
    return 0;
}