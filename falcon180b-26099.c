//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: dynamic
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

void shuffleDeck(char deck[ROWS * COLS]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS * COLS; i++) {
        deck[i] = (char) ('A' + rand() % 26);
    }
}

void dealCards(char deck[ROWS * COLS], char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = deck[i * COLS + j];
        }
    }
}

int main() {
    char deck[ROWS * COLS];
    char board[ROWS][COLS];
    initBoard(board);
    shuffleDeck(deck);
    dealCards(deck, board);
    printBoard(board);
    return 0;
}