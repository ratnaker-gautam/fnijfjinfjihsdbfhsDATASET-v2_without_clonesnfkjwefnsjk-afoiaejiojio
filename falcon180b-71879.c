//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROPS 100
#define PROB 0.5

int grid[SIZE][SIZE];

void initGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void printGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("X ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

void percolate(int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE || grid[x][y] == 1) {
        return;
    }
    grid[x][y] = 1;
    percolate(x - 1, y);
    percolate(x + 1, y);
    percolate(x, y - 1);
    percolate(x, y + 1);
}

int main() {
    srand(time(NULL));
    initGrid();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if (grid[x][y] == 0 && rand() % 100 < PROB * 100) {
            grid[x][y] = 1;
            percolate(x, y);
        }
    }
    printGrid();
    return 0;
}