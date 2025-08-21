//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100 //size of the grid
#define DROPS 100 //number of drops
#define THRESHOLD 0.5 //percolation threshold

int grid[SIZE][SIZE]; //grid to hold water drops
int numDrops; //number of drops currently on the grid

void init() {
    srand(time(0));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
    numDrops = 0;
}

void placeDrop() {
    int x, y;
    do {
        x = rand() % SIZE;
        y = rand() % SIZE;
    } while (grid[x][y] == 1);
    grid[x][y] = 1;
    numDrops++;
}

void checkPercolation() {
    int count = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }
    if (count >= THRESHOLD * SIZE * SIZE) {
        printf("Percolation occurs at %d drops.\n", numDrops);
        exit(0);
    }
}

int main() {
    init();
    for (int i = 0; i < DROPS; i++) {
        placeDrop();
        checkPercolation();
    }
    printf("No percolation occurs after %d drops.\n", DROPS);
    return 0;
}