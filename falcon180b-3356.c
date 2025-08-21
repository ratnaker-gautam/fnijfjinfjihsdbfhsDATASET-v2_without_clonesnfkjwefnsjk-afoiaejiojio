//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define NEIGHBOR_COUNT 8

int board[HEIGHT][WIDTH];

void initBoard() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && board[(y + i + HEIGHT) % HEIGHT][(x + j + WIDTH) % WIDTH]) {
                count++;
            }
        }
    }
    return count;
}

void nextGeneration() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(i, j);
            if (board[i][j] == 1) {
                if (neighbors < 2) {
                    board[i][j] = 0;
                } else if (neighbors > 3) {
                    board[i][j] = 0;
                }
            } else {
                if (neighbors == 3) {
                    board[i][j] = 1;
                }
            }
        }
    }
}

int main() {
    initBoard();
    int generation = 0;
    while (1) {
        printBoard();
        nextGeneration();
        generation++;
        if (generation == 100) {
            break;
        }
    }
    return 0;
}