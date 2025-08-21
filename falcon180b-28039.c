//Falcon-180B DATASET v1.0 Category: Checkers Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8 // size of the board

int board[SIZE][SIZE]; // the board

void initBoard() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void drawBoard() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("X ");
            } else if (board[i][j] == 2) {
                printf("O ");
            } else {
                printf("%d ", board[i][j]);
            }
        }
        printf("\n");
    }
}

int checkWin() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return 1;
        }
    }
    for (i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][2] && board[i][2] == board[i][4]) {
            return 1;
        }
        if (board[0][i] == board[2][i] && board[2][i] == board[4][i]) {
            return 1;
        }
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }
    return 0;
}

int checkTie() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

void playGame() {
    int player = 1;
    int move = 0;
    int i, j;
    int validMove = 0;
    int input;
    initBoard();
    while (1) {
        drawBoard();
        printf("Player %d's turn\n", player);
        validMove = 0;
        while (!validMove) {
            printf("Enter your move (row col): ");
            scanf("%d %d", &i, &j);
            if (i >= 0 && i < SIZE && j >= 0 && j < SIZE && board[i][j] == 0) {
                board[i][j] = player;
                validMove = 1;
            } else {
                printf("Invalid move\n");
            }
        }
        if (checkWin()) {
            printf("Player %d wins!\n", player);
            break;
        } else if (checkTie()) {
            printf("Tie game!\n");
            break;
        }
        player = 3 - player;
        move++;
    }
}

int main() {
    srand(time(NULL));
    playGame();
    return 0;
}