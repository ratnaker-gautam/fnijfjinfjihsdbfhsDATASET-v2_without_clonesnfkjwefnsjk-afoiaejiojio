//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

int main() {
    srand(time(NULL));

    int playerX = rand() % 10;
    int playerY = rand() % 10;
    bool gameOver = false;

    char gameBoard[10][10];

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            gameBoard[i][j] = '.';
        }
    }

    gameBoard[playerX][playerY] = 'X';

    while (!gameOver) {
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                if (gameBoard[i][j] == '.') {
                    int moveX = rand() % 3 - 1 + i;
                    int moveY = rand() % 3 - 1 + j;

                    if (moveX >= 0 && moveX < 10 && moveY >= 0 && moveY < 10 && gameBoard[moveX][moveY] == '.') {
                        gameBoard[i][j] = '.';
                        gameBoard[moveX][moveY] = 'X';
                    }
                }
            }
        }

        if (gameBoard[playerX][playerY]!= 'X') {
            gameOver = true;
        }

        system("clear");

        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                printf("%c", gameBoard[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}