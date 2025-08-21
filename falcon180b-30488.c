//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define POPULATION 200
#define MAX_NEIGHBOURS 8
#define DEAD 0
#define ALIVE 1

int matrix[ROWS][COLS];
int nextMatrix[ROWS][COLS];

void initMatrix() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            matrix[i][j] = rand() % 2;
        }
    }
}

void printMatrix() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (matrix[i][j] == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int countNeighbours(int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS) {
                if (matrix[nx][ny] == ALIVE) {
                    count++;
                }
            }
        }
    }
    return count;
}

void nextGeneration() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int neighbours = countNeighbours(i, j);
            if (matrix[i][j] == ALIVE) {
                if (neighbours < 2 || neighbours > 3) {
                    nextMatrix[i][j] = DEAD;
                } else {
                    nextMatrix[i][j] = ALIVE;
                }
            } else {
                if (neighbours == 3) {
                    nextMatrix[i][j] = ALIVE;
                } else {
                    nextMatrix[i][j] = DEAD;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initMatrix();
    int generation = 0;
    while (1) {
        printMatrix();
        nextGeneration();
        generation++;
        if (generation % 10 == 0) {
            printf("Generation: %d\n", generation);
        }
        usleep(100000);
    }
    return 0;
}