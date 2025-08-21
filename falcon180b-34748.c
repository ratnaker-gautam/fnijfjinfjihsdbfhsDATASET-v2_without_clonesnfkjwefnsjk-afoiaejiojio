//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 3
#define EMPTY '.'
#define PLAYER1 'X'
#define PLAYER2 'O'

char board[ROWS][COLS];
int turn = 0;
int player = 0;

void initBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void printBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isBoardFull() {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == EMPTY) {
                count++;
            }
        }
    }
    return count;
}

int getPlayer() {
    if (turn % 2 == 0) {
        return PLAYER1;
    } else {
        return PLAYER2;
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    printf("Welcome to Tic-Tac-Toe\n");
    while (isBoardFull()) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        if (board[x][y] == EMPTY) {
            board[x][y] = getPlayer();
            printf("Player %d plays at (%d,%d)\n", player + 1, x, y);
            turn++;
            player =!player;
        }
    }
    printBoard();
    return 0;
}