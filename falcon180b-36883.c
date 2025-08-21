//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define BOARD_SIZE (WIDTH * HEIGHT)

int board[BOARD_SIZE];
int neighbors[BOARD_SIZE];

void initializeBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = rand() % 2;
    }
}

void printBoard() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (board[i * HEIGHT + j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void countNeighbors() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        int count = 0;
        int x = i % WIDTH;
        int y = i / WIDTH;
        for (int j = -1; j <= 1; j++) {
            for (int k = -1; k <= 1; k++) {
                if (j == 0 && k == 0) {
                    continue;
                }
                int index = (y + j + HEIGHT) % HEIGHT * WIDTH + x + k;
                if (index >= 0 && index < BOARD_SIZE) {
                    count += board[index];
                }
            }
        }
        neighbors[i] = count;
    }
}

void nextGeneration() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        int aliveNeighbors = neighbors[i];
        if (board[i] == 1) {
            if (aliveNeighbors < 2 || aliveNeighbors > 3) {
                board[i] = 0;
            }
        } else {
            if (aliveNeighbors == 3) {
                board[i] = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initializeBoard();
    printBoard();
    countNeighbors();
    nextGeneration();
    printBoard();
    return 0;
}