//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4

void init_board(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = '*';
        }
    }
}

void print_board(const char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int match(char board[ROWS][COLS], int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS || board[row][col]!= '*') {
        return 0;
    }
    return 1;
}

void flip_card(char board[ROWS][COLS], int row, int col) {
    if (match(board, row, col)) {
        board[row][col] = 'O';
    } else {
        board[row][col] = 'X';
    }
}

int main() {
    srand(time(NULL));
    char board[ROWS][COLS];
    init_board(board);
    int moves = 0;
    int matches = 0;
    while (matches < ROWS * COLS / 2) {
        int row, col;
        do {
            row = rand() % ROWS;
            col = rand() % COLS;
        } while (!match(board, row, col));
        flip_card(board, row, col);
        print_board(board);
        moves++;
    }
    printf("You made %d moves.\n", moves);
    return 0;
}