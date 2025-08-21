//Falcon-180B DATASET v1.0 Category: Chess engine ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define EMPTY_CELL '.'
#define BLACK_CELL 'B'
#define WHITE_CELL 'W'

void print_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(char board[BOARD_SIZE][BOARD_SIZE], int from_row, int from_col, int to_row, int to_col) {
    // Check if the move is within the board
    if (from_row < 0 || from_row >= BOARD_SIZE || from_col < 0 || from_col >= BOARD_SIZE ||
        to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
        return 0;
    }

    // Check if the move is legal
    if (board[to_row][to_col]!= EMPTY_CELL) {
        return 0;
    }

    return 1;
}

void make_move(char board[BOARD_SIZE][BOARD_SIZE], int from_row, int from_col, int to_row, int to_col) {
    board[to_row][to_col] = board[from_row][from_col];
    board[from_row][from_col] = EMPTY_CELL;
}

int main() {
    srand(time(NULL));

    char board[BOARD_SIZE][BOARD_SIZE];
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            board[i][j] = EMPTY_CELL;
        }
    }

    // Place pieces randomly
    for (int i = 0; i < 16; ++i) {
        int row = rand() % BOARD_SIZE;
        int col = rand() % BOARD_SIZE;

        while (!is_valid_move(board, row, col, row, col)) {
            row = rand() % BOARD_SIZE;
            col = rand() % BOARD_SIZE;
        }

        if (i % 2 == 0) {
            board[row][col] = BLACK_CELL;
        } else {
            board[row][col] = WHITE_CELL;
        }
    }

    print_board(board);

    return 0;
}