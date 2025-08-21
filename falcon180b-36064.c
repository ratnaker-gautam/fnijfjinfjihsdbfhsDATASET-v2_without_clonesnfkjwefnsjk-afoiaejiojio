//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROPS 100

int grid[SIZE][SIZE];
int numDrops = 0;

void initGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void addDrop(int x, int y) {
    grid[x][y] = 1;
    numDrops++;
}

int countDrops(int x, int y) {
    int count = 0;
    if (grid[x-1][y] == 1) count++;
    if (grid[x+1][y] == 1) count++;
    if (grid[x][y-1] == 1) count++;
    if (grid[x][y+1] == 1) count++;
    return count;
}

void percolation() {
    srand(time(NULL));
    initGrid();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if (countDrops(x, y) == 0 && numDrops < SIZE*SIZE) {
            addDrop(x, y);
        }
    }
    printf("Percolation with %d drops:\n", numDrops);
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    percolation();
    return 0;
}