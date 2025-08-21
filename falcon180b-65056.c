//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define NEIGHBORS 8

int board[SIZE][SIZE];

void initBoard() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

void nextGeneration() {
    int newBoard[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int aliveNeighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if ((k!= 0 || l!= 0) && (i + k >= 0 && i + k < SIZE) && (j + l >= 0 && j + l < SIZE)) {
                        aliveNeighbors += board[i + k][j + l];
                    }
                }
            }
            if (board[i][j] == 1 && (aliveNeighbors < 2 || aliveNeighbors > 3)) {
                newBoard[i][j] = 0;
            } else if (board[i][j] == 0 && aliveNeighbors == 3) {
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
    initBoard();
    printf("Initial board:\n");
    printBoard();

    for (int i = 0; i < 10; i++) {
        nextGeneration();
        printf("\nGeneration %d:\n", i + 1);
        printBoard();
        sleep(1);
    }

    return 0;
}