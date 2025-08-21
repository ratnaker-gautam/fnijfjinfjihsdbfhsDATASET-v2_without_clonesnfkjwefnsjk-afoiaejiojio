//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30
#define BOARD_SIZE (WIDTH * HEIGHT)
#define NEIGHBORS 8
#define RULES 3

enum {
    EMPTY = 0,
    ALIVE = 1
};

int board[BOARD_SIZE];

void initializeBoard() {
    srand(time(NULL));

    for (int i = 0; i < BOARD_SIZE; ++i) {
        board[i] = rand() % 2;
    }
}

void printBoard() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%d ", board[i * WIDTH + j]);
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;

    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            int index = (y + i) * WIDTH + x + j;

            if (index >= 0 && index < BOARD_SIZE) {
                count += board[index];
            } else if (index == -1 || index == BOARD_SIZE - 1 || index == BOARD_SIZE * (HEIGHT - 1) - 1) {
                count += 0;
            } else {
                count += 1;
            }
        }
    }

    return count;
}

void nextGeneration() {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        int x = i % WIDTH;
        int y = i / WIDTH;

        int neighbors = countNeighbors(x, y);

        if (board[i] == ALIVE) {
            if (neighbors < 2) {
                board[i] = EMPTY;
            } else if (neighbors > 3) {
                board[i] = EMPTY;
            }
        } else {
            if (neighbors == 3) {
                board[i] = ALIVE;
            }
        }
    }
}

int main() {
    initializeBoard();

    while (1) {
        printBoard();
        nextGeneration();
        printf("\n");
    }

    return 0;
}