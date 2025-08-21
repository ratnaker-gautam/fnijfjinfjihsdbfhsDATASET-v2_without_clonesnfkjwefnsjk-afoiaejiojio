//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4

void initBoard(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = '*';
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
    int turns = 0;

    while (matches < ROWS * COLS / 2) {
        int row1, col1, row2, col2;
        do {
            row1 = rand() % ROWS;
            col1 = rand() % COLS;
        } while (board[row1][col1]!= '*');

        do {
            row2 = rand() % ROWS;
            col2 = rand() % COLS;
        } while (board[row2][col2]!= '*');

        if (row1 == row2 && col1 == col2) {
            matches++;
            board[row1][col1] = board[row2][col2] = 'O';
        } else {
            board[row1][col1] = board[row2][col2] = 'X';
        }

        printBoard(board);
        turns++;
    }

    printf("You took %d turns to match all pairs.\n", turns);

    return 0;
}