//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define BLACK 1
#define WHITE 2
#define EMPTY 0

int board[BOARD_SIZE][BOARD_SIZE];

void initBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board[i][j] = EMPTY;
            } else if (i < 3) {
                board[i][j] = BLACK;
            } else if (i > 4) {
                board[i][j] = WHITE;
            } else {
                board[i][j] = EMPTY;
            }
        }
    }
}

void printBoard() {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j]) {
                case BLACK:
                    printf("B ");
                    break;
                case WHITE:
                    printf("W ");
                    break;
                case EMPTY:
                    printf("  ");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    initBoard();
    printBoard();

    return 0;
}