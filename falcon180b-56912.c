//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void initBoard(char board[][10]) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            board[i][j] = '*';
        }
    }
}

void printBoard(char board[][10]) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char board[10][10];
    initBoard(board);

    int playerX = 0;
    int playerY = 0;
    int computerX = 9;
    int computerY = 9;

    while (1) {
        printBoard(board);

        int move = rand() % 2;
        if (move == 0) {
            playerX++;
            if (playerX == 10) {
                playerX = 0;
                playerY++;
            }
            if (board[playerY][playerX]!= '*') {
                board[playerY][playerX] = 'X';
            }
        } else {
            computerX--;
            if (computerX == -1) {
                computerX = 9;
                computerY--;
            }
            if (board[computerY][computerX]!= '*') {
                board[computerY][computerX] = 'O';
            }
        }

        if (board[playerY][playerX] == 'X' && board[computerY][computerX] == 'O') {
            printf("Computer wins!\n");
            break;
        } else if (board[playerY][playerX] == 'O' && board[computerY][computerX] == 'X') {
            printf("Player wins!\n");
            break;
        }
    }

    return 0;
}