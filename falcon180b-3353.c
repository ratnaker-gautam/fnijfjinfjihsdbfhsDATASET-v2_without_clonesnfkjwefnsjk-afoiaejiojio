//Falcon-180B DATASET v1.0 Category: Chess AI ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8
#define WHITE 1
#define BLACK -1
#define EMPTY 0

void initBoard(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void printBoard(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == WHITE) {
                printf(" %c ", 'A' + i);
            } else if (board[i][j] == BLACK) {
                printf(" %c ", 'A' + i);
            } else {
                printf(" %c ", 'A' + i);
            }
        }
        printf("\n");
    }
}

int isLegalMove(int board[SIZE][SIZE], int fromRow, int fromCol, int toRow, int toCol) {
    int dx = toCol - fromCol;
    int dy = toRow - fromRow;

    if (dx == 0 && dy == 0) {
        return 0;
    } else if (dx == 0 && dy == 1 && board[toRow][toCol] == EMPTY) {
        return 1;
    } else if (dx == 0 && dy == -1 && board[toRow][toCol] == EMPTY) {
        return 1;
    } else if (dx == 1 && dy == 0 && board[toRow][toCol] == EMPTY) {
        return 1;
    } else if (dx == -1 && dy == 0 && board[toRow][toCol] == EMPTY) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    srand(time(NULL));

    int board[SIZE][SIZE];
    initBoard(board);

    int player = WHITE;
    int x, y;

    while (1) {
        system("clear");
        printBoard(board);

        int validMove = 0;
        while (!validMove) {
            x = rand() % SIZE;
            y = rand() % SIZE;

            if (isLegalMove(board, x, y, x, y)) {
                board[x][y] = player;
                validMove = 1;
            }
        }

        player = -player;
    }

    return 0;
}