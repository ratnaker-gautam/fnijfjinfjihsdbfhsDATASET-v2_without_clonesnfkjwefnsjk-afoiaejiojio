//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define NEIGHBORS 8

int board[HEIGHT][WIDTH];

void initBoard(void) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(void) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i + j!= 0) && (x + i >= 0) && (x + i < HEIGHT) && (y + j >= 0) && (y + j < WIDTH)) {
                count += board[x + i][y + j];
            }
        }
    }
    return count;
}

void nextGeneration(void) {
    int i, j;
    for (i = 1; i < HEIGHT - 1; i++) {
        for (j = 1; j < WIDTH - 1; j++) {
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

int main(void) {
    srand(time(NULL));
    initBoard();
    int generation = 0;

    while (1) {
        printf("Generation %d\n", generation);
        printBoard();
        nextGeneration();
        generation++;
        usleep(100000);
    }

    return 0;
}