//Falcon-180B DATASET v1.0 Category: Table Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define BOARD_ROWS (BOARD_SIZE * BOARD_SIZE)
#define BOARD_COLS (BOARD_SIZE * BOARD_SIZE)

enum { X, O };

void draw_board(char board[BOARD_ROWS][BOARD_COLS]) {
    int i, j;
    for (i = 0; i < BOARD_ROWS; i++) {
        for (j = 0; j < BOARD_COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(char board[BOARD_ROWS][BOARD_COLS], int row, int col) {
    if (row < 0 || row >= BOARD_ROWS || col < 0 || col >= BOARD_COLS) {
        return 0;
    }
    if (board[row][col]!= '-') {
        return 0;
    }
    return 1;
}

int get_empty_cells(char board[BOARD_ROWS][BOARD_COLS]) {
    int count = 0;
    int i, j;
    for (i = 0; i < BOARD_ROWS; i++) {
        for (j = 0; j < BOARD_COLS; j++) {
            if (board[i][j] == '-') {
                count++;
            }
        }
    }
    return count;
}

int main() {
    char board[BOARD_ROWS][BOARD_COLS] = { { '0', '1', '2' }, { '3', '4', '5' }, { '6', '7', '8' } };
    int player = X;
    int moves = 0;
    srand(time(NULL));

    while (get_empty_cells(board) > 0) {
        int row, col;
        row = rand() % BOARD_ROWS;
        col = rand() % BOARD_COLS;

        if (is_valid_move(board, row, col)) {
            board[row][col] = player == X? 'X' : 'O';
            player = player == X? O : X;
            moves++;
        }
    }

    draw_board(board);

    if (moves % 2 == 0) {
        printf("Tie game.\n");
    } else {
        printf("Player %c wins!\n", player == X? 'X' : 'O');
    }

    return 0;
}