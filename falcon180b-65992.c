//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define N 9

void print_board(int board[N][N]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int board[N][N], int row, int col, int num) {
    int i, j;

    // Check row
    for (i = 0; i < N; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }

    // Check column
    for (i = 0; i < N; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }

    // Check box
    int box_row = row - row % 3;
    int box_col = col - col % 3;
    for (i = box_row; i < box_row + 3; i++) {
        for (j = box_col; j < box_col + 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

int solve_sudoku(int board[N][N]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (board[i][j] == 0) {
                int num = 1;
                while (!is_valid(board, i, j, num)) {
                    num++;
                }
                board[i][j] = num;
            }
        }
    }
    return 1;
}

int main() {
    int board[N][N];
    int i, j;

    // Initialize board with zeros
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            board[i][j] = 0;
        }
    }

    // Read in Sudoku puzzle from user
    printf("Enter Sudoku puzzle:\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            scanf("%d", &board[i][j]);
        }
    }

    // Solve Sudoku
    solve_sudoku(board);

    // Print solution
    printf("Solution:\n");
    print_board(board);

    return 0;
}