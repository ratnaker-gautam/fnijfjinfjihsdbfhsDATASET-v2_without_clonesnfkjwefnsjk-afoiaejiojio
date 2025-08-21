//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define N 9
#define SIZE ((N + 2) * (N + 2))

void print_board(int board[N][N]) {
    int i, j;
    printf("------------------\n");

    for (i = 0; i < N; i++) {
        printf("|");
        for (j = 0; j < N; j++) {
            printf("%d  ", board[i][j]);
            if (j < N - 1)
                printf("|");
        }
        printf("\n");
        if (i < N - 1) {
            printf("------------------\n");
        }
    }

    printf("------------------\n");
}

bool is_valid(int board[N][N], int row, int col, int num) {
    int i;
    for (i = 0; i < N; i++) {
        if (board[row][i] == num)
            return false;
        if (board[i][col] == num)
            return false;
    }

    int box_row = row - row % 3, box_col = col - col % 3;
    for (i = box_row; i < box_row + 3; i++) {
        for (int j = box_col; j < box_col + 3; j++) {
            if (board[i][j] == num)
                return false;
        }
    }

    return true;
}

bool solve_sudoku(int board[N][N], int row, int col) {
    if (row > N || col > N) {
        if (row == N + 1)
            return true;
        row = 0;
        col++;
    }

    if (board[row][col] != 0) {
        solve_sudoku(board, row, col + 1);
    } else {
        for (int num = 1; num <= N; num++) {
            if (is_valid(board, row, col, num)) {
                board[row][col] = num;
                if (solve_sudoku(board, row, col + 1))
                    return true;
                board[row][col] = 0;
            }
        }
    }

    return false;
}

void generate_random_board(int board[N][N]) {
    int row, col, num;
    srand(time(NULL));

    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            do {
                num = rand() % (N + 1);
            } while (board[row][col] != 0 && num != board[row][col]);
            board[row][col] = num;
        }
    }
}

int main() {
    int board[N][N], row, col;
    bool success;

    printf("Generated Sudoku:\n");
    generate_random_board(board);
    print_board(board);

    printf("\nSolved Sudoku:\n");
    success = solve_sudoku(board, 0, 0);
    if (success)
        print_board(board);
    else
        printf("Could not solve this Sudoku.\n");

    return 0;
}