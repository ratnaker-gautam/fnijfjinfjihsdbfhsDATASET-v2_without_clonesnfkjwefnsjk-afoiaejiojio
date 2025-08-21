//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BOARD_SIZE 50
#define GENERATIONS 10

void initBoard(bool board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(bool board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (board[i][j]) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void nextGeneration(bool board[BOARD_SIZE][BOARD_SIZE]) {
    bool newBoard[BOARD_SIZE][BOARD_SIZE];
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            int aliveNeighbors = 0;
            if (i > 0 && board[i - 1][j]) {
                ++aliveNeighbors;
            }
            if (i < BOARD_SIZE - 1 && board[i + 1][j]) {
                ++aliveNeighbors;
            }
            if (j > 0 && board[i][j - 1]) {
                ++aliveNeighbors;
            }
            if (j < BOARD_SIZE - 1 && board[i][j + 1]) {
                ++aliveNeighbors;
            }
            if (aliveNeighbors == 3 || aliveNeighbors == 2 && board[i][j]) {
                newBoard[i][j] = true;
            } else {
                newBoard[i][j] = false;
            }
        }
    }
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    bool board[BOARD_SIZE][BOARD_SIZE];
    initBoard(board);
    for (int i = 0; i < GENERATIONS; ++i) {
        printBoard(board);
        nextGeneration(board);
    }
    return 0;
}