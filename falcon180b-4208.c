//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define MAX_TRIES 1000

void init_board(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

int is_valid_row(int board[SIZE][SIZE], int row) {
    for (int i = 0; i < SIZE; i++) {
        if (board[row][i] == board[row][0]) {
            return 0;
        }
    }
    return 1;
}

int is_valid_col(int board[SIZE][SIZE], int col) {
    for (int i = 0; i < SIZE; i++) {
        if (board[0][col] == board[i][col]) {
            return 0;
        }
    }
    return 1;
}

int is_valid_square(int board[SIZE][SIZE], int row, int col) {
    int start_row = row - row % 3;
    int start_col = col - col % 3;
    for (int i = start_row; i < start_row + 3; i++) {
        for (int j = start_col; j < start_col + 3; j++) {
            if (board[i][j] == board[row][col]) {
                return 0;
            }
        }
    }
    return 1;
}

void print_board(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    init_board(board);
    int tries = 0;
    while (tries < MAX_TRIES) {
        int row = rand() % SIZE;
        int col = rand() % SIZE;
        if (board[row][col] == 0) {
            for (int i = 0; i < SIZE; i++) {
                if (!is_valid_row(board, row) ||!is_valid_col(board, col) ||!is_valid_square(board, row, col)) {
                    board[row][col] = 0;
                } else {
                    board[row][col] = ++tries;
                    break;
                }
            }
        }
        if (tries == MAX_TRIES) {
            printf("Failed to generate valid Sudoku board after %d tries.\n", MAX_TRIES);
            return 1;
        }
    }
    print_board(board);
    return 0;
}