//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30

int board[HEIGHT][WIDTH];

void initBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void nextGeneration() {
    int newBoard[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int liveNeighbors = 0;

            if (i > 0 && board[i - 1][j] == 1) {
                liveNeighbors++;
            }
            if (i < HEIGHT - 1 && board[i + 1][j] == 1) {
                liveNeighbors++;
            }
            if (j > 0 && board[i][j - 1] == 1) {
                liveNeighbors++;
            }
            if (j < WIDTH - 1 && board[i][j + 1] == 1) {
                liveNeighbors++;
            }

            if (liveNeighbors == 3 || liveNeighbors == 2 && board[i][j] == 1) {
                newBoard[i][j] = 1;
            } else {
                newBoard[i][j] = 0;
            }
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    srand(time(0));
    initBoard();

    int generation = 0;

    while (1) {
        printBoard();
        printf("Generation %d\n", generation);
        generation++;

        nextGeneration();

        usleep(500000);
    }

    return 0;
}