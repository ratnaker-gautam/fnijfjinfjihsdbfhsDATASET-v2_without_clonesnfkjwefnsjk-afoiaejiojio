//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define NEIGHBOURS 8

void init(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d", board[i][j]);
        }
        printf("\n");
    }
}

int countNeighbours(int board[SIZE][SIZE], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && board[(x + i + SIZE) % SIZE][(y + j + SIZE) % SIZE]) {
                count++;
            }
        }
    }
    return count;
}

void nextGeneration(int board[SIZE][SIZE]) {
    int newBoard[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int neighbours = countNeighbours(board, i, j);
            if (board[i][j] == 1 && neighbours < 2) {
                newBoard[i][j] = 0;
            } else if (board[i][j] == 0 && neighbours == 3) {
                newBoard[i][j] = 1;
            } else {
                newBoard[i][j] = board[i][j];
            }
        }
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    init(board);
    int aliveCells = 0;
    while (1) {
        printBoard(board);
        aliveCells = 0;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == 1) {
                    aliveCells++;
                }
            }
        }
        if (aliveCells == 0 || aliveCells == SIZE * SIZE) {
            break;
        }
        nextGeneration(board);
    }
    return 0;
}