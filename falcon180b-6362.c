//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROPSIZE 50
#define NUMDROPS 1000

int grid[SIZE][SIZE];
int numDrops;

void initGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void addDrop(int x, int y) {
    grid[x][y] = 1;
}

int checkDrop(int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return -1;
    }
    if (grid[x][y] == 1) {
        return 0;
    }
    return 1;
}

void percolate(int x, int y) {
    if (checkDrop(x - 1, y) == 1) {
        addDrop(x - 1, y);
    }
    if (checkDrop(x + 1, y) == 1) {
        addDrop(x + 1, y);
    }
    if (checkDrop(x, y - 1) == 1) {
        addDrop(x, y - 1);
    }
    if (checkDrop(x, y + 1) == 1) {
        addDrop(x, y + 1);
    }
}

int main() {
    srand(time(NULL));

    initGrid();

    for (int i = 0; i < NUMDROPS; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        while (checkDrop(x, y)!= 1) {
            x = rand() % SIZE;
            y = rand() % SIZE;
        }
        addDrop(x, y);
    }

    int numPercolated = 0;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                numPercolated++;
            }
        }
    }

    printf("%.2f%% of the grid has been percolated.\n", (float)numPercolated / (SIZE * SIZE) * 100.0);

    return 0;
}