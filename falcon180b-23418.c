//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#define SIZE 100

int board[SIZE][SIZE];

void initBoard() {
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

void gameOfLife() {
    while (1) {
        usleep(100000);
        int newBoard[SIZE][SIZE];

        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                int aliveNeighbours = 0;

                if (i > 0 && board[i - 1][j] == 1) {
                    aliveNeighbours++;
                }
                if (i < SIZE - 1 && board[i + 1][j] == 1) {
                    aliveNeighbours++;
                }
                if (j > 0 && board[i][j - 1] == 1) {
                    aliveNeighbours++;
                }
                if (j < SIZE - 1 && board[i][j + 1] == 1) {
                    aliveNeighbours++;
                }

                if (aliveNeighbours == 3) {
                    newBoard[i][j] = 1;
                } else if (aliveNeighbours > 3) {
                    newBoard[i][j] = 0;
                } else if (aliveNeighbours == 2 && board[i][j] == 1) {
                    newBoard[i][j] = 1;
                } else {
                    newBoard[i][j] = 0;
                }
            }
        }

        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                board[i][j] = newBoard[i][j];
            }
        }
        printBoard();
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    gameOfLife();
    return 0;
}