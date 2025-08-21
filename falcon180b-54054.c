//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROPS 1000
#define RANDOM_SEED (unsigned int) time(NULL)

int grid[SIZE][SIZE];
int numDrops = 0;

void initGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void addDrop() {
    int x, y;
    do {
        x = rand() % SIZE;
        y = rand() % SIZE;
    } while (grid[x][y] == 1);
    grid[x][y] = 1;
    numDrops++;
}

void printGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(RANDOM_SEED);
    initGrid();
    for (int i = 0; i < DROPS; i++) {
        addDrop();
        printGrid();
        printf("Drops: %d\n", numDrops);
    }
    return 0;
}