//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 25
#define NEIGHBORS 8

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
            if (board[i][j] == 1) {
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
            int nx = (x + i) % HEIGHT;
            int ny = (y + j) % WIDTH;
            if (nx >= 0 && ny >= 0 && nx < HEIGHT && ny < WIDTH) {
                count += board[nx][ny];
            }
        }
    }
    return count;
}

void nextGeneration() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(i, j);
            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}

int main() {
    initBoard();
    int generation = 0;
    while (1) {
        printBoard();
        printf("Generation %d\n", generation);
        nextGeneration();
        generation++;
        if (generation == 50) {
            break;
        }
        fflush(stdout);
        usleep(100000);
    }
    return 0;
}