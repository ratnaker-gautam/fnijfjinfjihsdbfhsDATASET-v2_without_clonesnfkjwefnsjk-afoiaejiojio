//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30

void initBoard(int board[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = rand() % 2;
        }
    }
}

void printBoard(int board[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%d ", board[y][x]);
        }
        printf("\n");
    }
}

void nextGeneration(int board[HEIGHT][WIDTH]) {
    int newBoard[HEIGHT][WIDTH];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int aliveNeighbors = 0;

            if (x > 0 && board[y][x - 1]) {
                aliveNeighbors++;
            }
            if (x < WIDTH - 1 && board[y][x + 1]) {
                aliveNeighbors++;
            }
            if (y > 0 && board[y - 1][x]) {
                aliveNeighbors++;
            }
            if (y < HEIGHT - 1 && board[y + 1][x]) {
                aliveNeighbors++;
            }

            if (aliveNeighbors == 1 || aliveNeighbors == 2) {
                newBoard[y][x] = 1;
            } else if (aliveNeighbors == 3) {
                newBoard[y][x] = board[y][x];
            } else {
                newBoard[y][x] = 0;
            }
        }
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = newBoard[y][x];
        }
    }
}

int main() {
    srand(time(NULL));

    int board[HEIGHT][WIDTH];
    initBoard(board);

    while (1) {
        printBoard(board);
        nextGeneration(board);
        usleep(100000);
    }

    return 0;
}