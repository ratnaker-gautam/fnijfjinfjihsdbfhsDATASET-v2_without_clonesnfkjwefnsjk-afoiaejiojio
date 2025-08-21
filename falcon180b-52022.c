//Falcon-180B DATASET v1.0 Category: Chess engine ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8
#define RANDOM_NUMBER (rand() % 500) + 1

char board[SIZE][SIZE];

void initBoard() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = '\0';
        }
    }
}

void drawBoard() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void placeRandomPiece() {
    int x, y;
    char piece;
    srand(time(NULL));
    x = (int) (RANDOM_NUMBER % SIZE);
    y = (int) (RANDOM_NUMBER % SIZE);
    if (board[x][y] == '\0') {
        piece = (char) (rand() % 3 + '0');
        board[x][y] = piece;
    }
}

int main() {
    int i, j;
    initBoard();
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            placeRandomPiece();
        }
    }
    drawBoard();
    return 0;
}