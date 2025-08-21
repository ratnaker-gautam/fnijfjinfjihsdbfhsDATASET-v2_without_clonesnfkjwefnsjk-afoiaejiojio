//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 30
#define SIZE (WIDTH * HEIGHT)
#define NEIGHBORS 8

typedef enum {
    EMPTY = 0,
    ALIVE = 1,
    DEAD = 2
} Cell;

Cell board[SIZE];

void init() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        board[i] = (Cell)rand() % 3;
    }
}

void printBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i * WIDTH + j] == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;

            int nx = x + i;
            int ny = y + j;

            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                count += (board[ny * WIDTH + nx] == ALIVE);
            }
        }
    }
    return count;
}

void nextGeneration() {
    for (int i = 0; i < SIZE; i++) {
        int aliveNeighbors = countNeighbors(i % WIDTH, i / WIDTH);

        if (board[i] == ALIVE) {
            if (aliveNeighbors < 2) {
                board[i] = DEAD;
            }
        } else if (board[i] == DEAD) {
            if (aliveNeighbors == 3) {
                board[i] = ALIVE;
            }
        }
    }
}

int main() {
    init();
    while (1) {
        printBoard();
        nextGeneration();
        usleep(100000);
    }
    return 0;
}