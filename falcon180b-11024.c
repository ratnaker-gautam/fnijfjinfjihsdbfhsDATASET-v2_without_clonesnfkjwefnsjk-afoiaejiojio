//Falcon-180B DATASET v1.0 Category: Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define EMPTY '.'
#define PLAYER 'X'
#define COMPUTER 'O'
#define WIN 10

char board[ROWS][COLS];
int playerScore = 0;
int computerScore = 0;
int currentPlayer = 1;

void initBoard() {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void drawBoard() {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int checkWin() {
    int i, j, count = 0;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            if(board[i][j]!= EMPTY) {
                count++;
            }
        }
    }
    return count == (ROWS * COLS) / 2;
}

void switchPlayer() {
    if(currentPlayer == 1) {
        currentPlayer = 2;
    } else {
        currentPlayer = 1;
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    int playerMove;
    while(1) {
        drawBoard();
        int computerMove = rand() % (ROWS * COLS);
        while(board[computerMove / COLS][computerMove % COLS]!= EMPTY) {
            computerMove = rand() % (ROWS * COLS);
        }
        board[computerMove / COLS][computerMove % COLS] = COMPUTER;
        if(checkWin()) {
            printf("Computer wins!\n");
            computerScore++;
            initBoard();
            continue;
        }
        printf("Computer's turn:\n");
        drawBoard();
        switchPlayer();
    }
    return 0;
}