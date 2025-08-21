//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define DROPS 200

int grid[SIZE][SIZE];
int numDrops = 0;

void init() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void display() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int countAdj(int x, int y) {
    int count = 0;
    if (grid[x - 1][y] == 1) {
        count++;
    }
    if (grid[x + 1][y] == 1) {
        count++;
    }
    if (grid[x][y - 1] == 1) {
        count++;
    }
    if (grid[x][y + 1] == 1) {
        count++;
    }
    return count;
}

int percolates(int x, int y) {
    if (y == SIZE - 1) {
        return 1;
    }
    if (grid[x][y + 1] == 1) {
        return 1;
    }
    return 0;
}

void drop() {
    int i = rand() % SIZE;
    int j = rand() % SIZE;
    if (grid[i][j] == 0 && numDrops < DROPS) {
        grid[i][j] = 1;
        numDrops++;
    }
}

int main() {
    srand(time(NULL));
    init();
    int i;
    for (i = 0; i < DROPS; i++) {
        drop();
    }
    display();
    return 0;
}