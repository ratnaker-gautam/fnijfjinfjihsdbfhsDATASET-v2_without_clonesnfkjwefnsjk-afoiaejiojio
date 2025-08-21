//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define N 9

void print_board(int board[N][N]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", board[i][j]);
            if (j < N - 1)
                printf("|");
        }
        printf("\n");
        if (i < N - 1) {
            for (j = 0; j < N; j++) {
                if (j % 3 == 0 && j < N - 1)
                    printf("---+---+---");
                else if (j == N - 1)
                    printf("---");
                else
                    printf(" | ");
            }
            printf("\n");
        }
    }
}

bool is_valid(int board[N][N], int row, int col, int num) {
    int i;

    for (i = 0; i < N; i++) {
        if (board[row][i] == num || board[i][col] == num)
            return false;
    }

    int box_row = row - row % 3;
    int box_col = col - col % 3;

    for (i = box_row; i < box_row + 3; i++) {
        for (int j = box_col; j < box_col + 3; j++) {
            if (board[i][j] == num)
                return false;
        }
    }

    return true;
}

bool sudoku_solver(int board[N][N], int row, int col) {
    int num;

    if (row == N)
        return true;

    if (col == N)
        return sudoku_solver(board, row + 1, 0);

    if (board[row][col] != 0)
        return sudoku_solver(board, row, col + 1);

    for (num = 1; num <= N; num++) {
        if (is_valid(board, row, col, num)) {
            board[row][col] = num;
            if (sudoku_solver(board, row, col + 1))
                return true;
            board[row][col] = 0;
        }
    }

    return false;
}

int main() {
    int board[N][N];
    int i, j;

    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            board[i][j] = 0;

    bool success = false;

    while (success == false) {
        printf("Enter a Sudoku puzzle (use 0 for empty cells):\n");
        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                int c;
                scanf("%d%c", &c, &c);
                if (feof(stdin)) {
                    success = true;
                    break;
                }
                board[i][j] = c;
            }
            if (j < N - 1)
                printf("\n");
        }

        if (sudoku_solver(board, 0, 0)) {
            print_board(board);
            printf("\nSudoku puzzle solved!\n");
        } else {
            printf("Invalid puzzle. Please try again.\n");
        }
    }

    return 0;
}