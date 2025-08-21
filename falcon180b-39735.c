//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 100
#define THRESHOLD 0.5

int grid[ROWS][COLS];
int numDrops;
double threshold;

void initGrid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void addDrop() {
    int x, y;
    do {
        x = rand() % ROWS;
        y = rand() % COLS;
    } while (grid[x][y] == 1);
    grid[x][y] = 1;
    numDrops++;
}

int countAdjDrops(int x, int y) {
    int count = 0;
    if (y > 0 && grid[x][y-1] == 1) count++;
    if (y < COLS-1 && grid[x][y+1] == 1) count++;
    if (x > 0 && grid[x-1][y] == 1) count++;
    if (x < ROWS-1 && grid[x+1][y] == 1) count++;
    return count;
}

void percolate() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                int count = countAdjDrops(i, j);
                if (count >= threshold * (ROWS - 1)) {
                    grid[i][j] = 0;
                }
            }
        }
    }
}

int main() {
    initGrid();
    threshold = THRESHOLD;
    for (int i = 0; i < DROPS; i++) {
        addDrop();
        percolate();
    }
    printf("Total drops: %d\n", numDrops);
    return 0;
}