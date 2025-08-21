//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4

void initBoard(char board[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = '-';
        }
    }
}

void printBoard(char board[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int checkMatch(char board[][COLS], int row, int col) {
    if (board[row][col] == '-') {
        return 0;
    }

    int count = 1;
    while (row < ROWS - 1 && col < COLS - 1 && board[row][col] == board[row + 1][col + 1]) {
        row++;
        col++;
        count++;
    }

    if (count == 2) {
        return 1;
    } else {
        return 0;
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
            board[row][col] = rand() % 6 + 1;

            if (checkMatch(board, row, col)) {
                matches++;
            }
        }
    }

    printBoard(board);

    return 0;
}