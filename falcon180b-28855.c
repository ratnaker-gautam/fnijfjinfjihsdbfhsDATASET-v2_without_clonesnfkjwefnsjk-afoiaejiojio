//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define BOX_SIZE 3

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
            board[i][j] = rand() % 10;
        }
    }
}

int is_valid(int board[SIZE][SIZE], int row, int col, int num) {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        if (board[row][i] == num || board[i][col] == num) {
            return 0;
        }
    }

    int box_row = row - row % BOX_SIZE;
    int box_col = col - col % BOX_SIZE;

    for (i = box_row; i < box_row + BOX_SIZE; i++) {
        for (j = box_col; j < box_col + BOX_SIZE; j++) {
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
                int num = rand() % 10;
                while (!is_valid(board, i, j, num)) {
                    num = (num + 1) % 10;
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
    printf("Initial board:\n");
    print_board(board);
    solve_board(board);
    printf("Solved board:\n");
    print_board(board);
    return 0;
}