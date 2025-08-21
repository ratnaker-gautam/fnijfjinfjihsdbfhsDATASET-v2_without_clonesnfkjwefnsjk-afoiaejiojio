//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4

void initBoard(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = '-';
        }
    }
}

void printBoard(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int match(char board[ROWS][COLS], int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return 0;
    }

    if (board[row][col] == '-') {
        return 0;
    }

    return 1;
}

int checkWin(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS - 1; j++) {
            if (match(board, i, j) && match(board, i, j + 1)) {
                return 1;
            }
        }
    }

    for (i = 0; i < COLS; i++) {
        for (j = 0; j < ROWS - 1; j++) {
            if (match(board, j, i) && match(board, j + 1, i)) {
                return 1;
            }
        }
    }

    if (match(board, 0, 0) && match(board, 0, 1) && match(board, 0, 2)) {
        return 1;
    }

    if (match(board, 1, 0) && match(board, 1, 1) && match(board, 1, 2)) {
        return 1;
    }

    if (match(board, 2, 0) && match(board, 2, 1) && match(board, 2, 2)) {
        return 1;
    }

    if (match(board, 3, 0) && match(board, 3, 1) && match(board, 3, 2)) {
        return 1;
    }

    return 0;
}

int main() {
    srand(time(NULL));

    char board[ROWS][COLS];
    initBoard(board);

    int player = 1;
    int moves = 0;
    int gameWon = 0;

    while (!gameWon) {
        printBoard(board);

        int row, col;
        do {
            row = rand() % ROWS;
            col = rand() % COLS;
        } while (!match(board, row, col));

        board[row][col] = (player == 1)? 'X' : 'O';

        if (checkWin(board)) {
            gameWon = 1;
            printf("Player %d wins!\n", player);
        }

        player = (player == 1)? 2 : 1;
        moves++;
    }

    return 0;
}