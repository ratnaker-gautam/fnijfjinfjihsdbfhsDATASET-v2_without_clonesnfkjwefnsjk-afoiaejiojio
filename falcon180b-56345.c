//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: minimalist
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
    int attempts = 0;

    while (matches < ROWS * COLS / 2) {
        int row1 = rand() % ROWS;
        int col1 = rand() % COLS;
        int row2 = rand() % ROWS;
        int col2 = rand() % COLS;

        if (board[row1][col1] == board[row2][col2]) {
            board[row1][col1] = '*';
            board[row2][col2] = '*';
            matches++;
        } else {
            attempts++;
            board[row1][col1] = 'X';
            board[row2][col2] = 'X';
        }

        printBoard(board);

        if (matches == ROWS * COLS / 2) {
            printf("\nCongratulations! You won in %d attempts.\n", attempts);
            break;
        }
    }

    return 0;
}