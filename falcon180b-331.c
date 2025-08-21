//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 80
#define POPULATION_DENSITY 0.5
#define NEIGHBORS 8
#define ALIVE 1
#define DEAD 0

int board[HEIGHT][WIDTH];

void initBoard() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (board[i][j] == ALIVE) {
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
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < HEIGHT && y + j >= 0 && y + j < WIDTH)) {
                count += board[x + i][y + j];
            }
        }
    }
    return count;
}

void nextGeneration() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(i, j);
            if (board[i][j] == ALIVE && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = DEAD;
            } else if (board[i][j] == DEAD && neighbors == 3) {
                board[i][j] = ALIVE;
            }
        }
    }
}

int main() {
    srand(time(NULL));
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