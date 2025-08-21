//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 80
#define POPULATION 500
#define NUM_GENERATIONS 100

enum CellState {
    ALIVE = 1,
    DEAD = 0
};

void initBoard(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (board[i][j] == ALIVE) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void nextGeneration(int board[HEIGHT][WIDTH]) {
    int newBoard[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            int aliveNeighbors = 0;

            if (i > 0 && board[i - 1][j] == ALIVE) {
                ++aliveNeighbors;
            }

            if (i < HEIGHT - 1 && board[i + 1][j] == ALIVE) {
                ++aliveNeighbors;
            }

            if (j > 0 && board[i][j - 1] == ALIVE) {
                ++aliveNeighbors;
            }

            if (j < WIDTH - 1 && board[i][j + 1] == ALIVE) {
                ++aliveNeighbors;
            }

            if (aliveNeighbors == 3 || aliveNeighbors == 2 && board[i][j] == ALIVE) {
                newBoard[i][j] = ALIVE;
            } else {
                newBoard[i][j] = DEAD;
            }
        }
    }

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    srand(time(NULL));

    int board[HEIGHT][WIDTH];
    initBoard(board);

    for (int generation = 0; generation < NUM_GENERATIONS; ++generation) {
        printBoard(board);
        nextGeneration(board);
    }

    return 0;
}