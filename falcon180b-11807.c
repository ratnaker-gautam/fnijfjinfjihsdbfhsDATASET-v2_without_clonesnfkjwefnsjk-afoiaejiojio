//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 3
#define FULL 1
#define EMPTY 0

int grid[ROWS][COLS];
int numDrops;

void initGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = EMPTY;
        }
    }
}

void addDrop() {
    int x = rand() % ROWS;
    int y = rand() % COLS;

    while (grid[x][y]!= EMPTY) {
        x = rand() % ROWS;
        y = rand() % COLS;
    }

    grid[x][y] = FULL;
    numDrops++;
}

void percolate() {
    int count = 0;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == FULL) {
                count++;
            }
        }
    }

    if (count >= THRESHOLD) {
        printf("Percolation occurred at %d drops!\n", numDrops);
        exit(0);
    }
}

int main() {
    srand(time(NULL));

    initGrid();

    for (int i = 0; i < DROPS; i++) {
        addDrop();
    }

    percolate();

    return 0;
}