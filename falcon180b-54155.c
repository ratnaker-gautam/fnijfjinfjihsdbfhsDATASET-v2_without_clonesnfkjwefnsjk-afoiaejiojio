//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void generate_board(int board[9][9]) {
    int i, j;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            board[i][j] = rand() % 9 + 1;
        }
    }
}

int check_row(int board[9][9], int row, int num) {
    int i;
    for (i = 0; i < 9; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

int check_col(int board[9][9], int col, int num) {
    int i;
    for (i = 0; i < 9; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

int check_box(int board[9][9], int row, int col, int num) {
    int i, j;
    for (i = row - row % 3; i < row + row % 3; i++) {
        for (j = col - col % 3; j < col + col % 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

void print_board(int board[9][9]) {
    int i, j;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int board[9][9];
    generate_board(board);
    print_board(board);
    return 0;
}