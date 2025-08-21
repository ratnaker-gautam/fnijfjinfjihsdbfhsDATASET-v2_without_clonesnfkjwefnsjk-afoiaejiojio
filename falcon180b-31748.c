//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50

void initBoard(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(int board[SIZE][SIZE], int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            if (board[(x + i + SIZE) % SIZE][(y + j + SIZE) % SIZE])
                count++;
        }
    }
    return count;
}

void nextGeneration(int board[SIZE][SIZE]) {
    int i, j;
    int newBoard[SIZE][SIZE];
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int neighbors = countNeighbors(board, i, j);
            if (neighbors == 3) {
                newBoard[i][j] = 1;
            } else if (neighbors == 2) {
                newBoard[i][j] = board[i][j];
            } else {
                newBoard[i][j] = 0;
            }
        }
    }
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    initBoard(board);
    printBoard(board);
    int alive = 0;
    while (alive > 0) {
        nextGeneration(board);
        printBoard(board);
        alive = 0;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j]) {
                    alive++;
                }
            }
        }
    }
    return 0;
}