//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROPS 1000
#define ROWS 20
#define COLS 10

int grid[ROWS][COLS];
int numDrops;
int drops[DROPS][2];

void initGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void addDrop(int x, int y) {
    drops[numDrops][0] = x;
    drops[numDrops][1] = y;
    numDrops++;
}

void percolate() {
    for (int i = 0; i < numDrops; i++) {
        int x = drops[i][0];
        int y = drops[i][1];

        if (y >= ROWS - 1) {
            grid[y][x] = 1;
        } else if (grid[y + 1][x] == 0) {
            grid[y + 1][x] = 1;
        } else {
            grid[y][x] = 1;
        }
    }
}

int main() {
    srand(time(NULL));

    initGrid();

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % COLS;
        int y = rand() % ROWS;

        addDrop(x, y);
    }

    percolate();

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}