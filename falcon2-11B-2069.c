//Falcon2-11B DATASET v1.0 Category: Chess AI ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PI 3.14159265359

void printBoard(int board[][8], int numMoves);

int main() {
    int board[8][8] = {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };

    int numMoves = 0;

    srand(time(NULL));

    while (numMoves < 100) {
        int moveX = rand() % 8;
        int moveY = rand() % 8;

        if (board[moveX][moveY] == 0) {
            board[moveX][moveY] = 1;
            numMoves++;
            printf("Yay! A move was made at (%d, %d)\n", moveX, moveY);
        }
    }

    printBoard(board, numMoves);

    return 0;
}

void printBoard(int board[][8], int numMoves) {
    printf("Board after %d moves:\n", numMoves);

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == 1) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}