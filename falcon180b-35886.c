//Falcon-180B DATASET v1.0 Category: Chess AI ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8

void initBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '-';
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void placePiece(char board[SIZE][SIZE], char piece, int x, int y) {
    board[x][y] = piece;
}

int main() {
    srand(time(NULL));

    char board[SIZE][SIZE];
    initBoard(board);

    int x, y;
    char piece;

    for (int i = 0; i < 16; i++) {
        x = rand() % SIZE;
        y = rand() % SIZE;

        while (board[x][y]!= '-') {
            x = rand() % SIZE;
            y = rand() % SIZE;
        }

        piece = (i % 2 == 0)? 'W' : 'B';
        placePiece(board, piece, x, y);
    }

    printBoard(board);

    return 0;
}