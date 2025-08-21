//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: ultraprecise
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
    int matches = 0;
    int attempts = 0;

    initBoard(board);

    while (matches < ROWS * COLS / 2) {
        int row = rand() % ROWS;
        int col = rand() % COLS;

        if (board[row][col] == '-') {
            board[row][col] = '*';
            attempts++;

            if (attempts == 2) {
                if (row == rand() % ROWS && col == rand() % COLS) {
                    matches++;
                    attempts = 0;
                } else {
                    attempts = 0;
                    board[row][col] = '-';
                }
            }
        }
    }

    printf("Congratulations! You have completed the game with %d matches and %d attempts.\n", matches, attempts);

    return 0;
}