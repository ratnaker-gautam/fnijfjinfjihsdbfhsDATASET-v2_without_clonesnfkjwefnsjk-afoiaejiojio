//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4

void initBoard(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = '-';
        }
    }
}

void printBoard(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char board[ROWS][COLS];
    initBoard(board);

    int matches = 0;

    while (matches < ROWS * COLS / 2) {
        int row = rand() % ROWS;
        int col = rand() % COLS;

        if (board[row][col] == '-') {
            board[row][col] = 'X';

            if (row > 0 && board[row - 1][col] == 'X') {
                board[row - 1][col] = 'O';
                matches++;
            }

            if (row < ROWS - 1 && board[row + 1][col] == 'X') {
                board[row + 1][col] = 'O';
                matches++;
            }

            if (col > 0 && board[row][col - 1] == 'X') {
                board[row][col - 1] = 'O';
                matches++;
            }

            if (col < COLS - 1 && board[row][col + 1] == 'X') {
                board[row][col + 1] = 'O';
                matches++;
            }
        }
    }

    printBoard(board);

    return 0;
}