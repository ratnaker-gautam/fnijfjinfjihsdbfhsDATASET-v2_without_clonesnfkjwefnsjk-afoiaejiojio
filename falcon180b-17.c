//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define POPULATION 50

void createBoard(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(int board[HEIGHT][WIDTH]) {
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

void nextGeneration(int board[HEIGHT][WIDTH]) {
    int newBoard[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int aliveNeighbours = 0;

            if (i > 0 && board[i - 1][j] == 1) {
                aliveNeighbours++;
            }

            if (i < HEIGHT - 1 && board[i + 1][j] == 1) {
                aliveNeighbours++;
            }

            if (j > 0 && board[i][j - 1] == 1) {
                aliveNeighbours++;
            }

            if (j < WIDTH - 1 && board[i][j + 1] == 1) {
                aliveNeighbours++;
            }

            if (aliveNeighbours == 3 || aliveNeighbours == 2 && board[i][j] == 1) {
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
    srand(time(NULL));
    int board[HEIGHT][WIDTH];
    createBoard(board);

    while (1) {
        printBoard(board);
        nextGeneration(board);
        usleep(100000);
    }

    return 0;
}