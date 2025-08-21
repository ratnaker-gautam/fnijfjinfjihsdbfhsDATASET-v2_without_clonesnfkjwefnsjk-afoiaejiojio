//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9

void print_board(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void generate_board(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % SIZE;
        }
    }
}

int is_valid(int board[SIZE][SIZE], int row, int col, int num) {
    int i, j;

    // check row
    for (i = 0; i < SIZE; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }

    // check column
    for (i = 0; i < SIZE; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }

    // check 3x3 box
    int box_row = (row / 3) * 3;
    int box_col = (col / 3) * 3;
    for (i = box_row; i < box_row + 3; i++) {
        for (j = box_col; j < box_col + 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

void solve_board(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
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
    srand(time(NULL));
    int board[SIZE][SIZE];
    generate_board(board);
    print_board(board);
    solve_board(board);
    print_board(board);
    return 0;
}