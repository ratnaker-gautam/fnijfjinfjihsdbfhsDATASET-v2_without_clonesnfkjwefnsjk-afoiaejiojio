//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 5000
#define THRESHOLD 3

int grid[ROWS][COLS];
int numDrops;

void initGrid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    numDrops = 0;
}

void displayGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j]) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int countAdjDrops(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y]) count++;
    if (x < COLS-1 && grid[x+1][y]) count++;
    if (y > 0 && grid[x][y-1]) count++;
    if (y < ROWS-1 && grid[x][y+1]) count++;
    return count;
}

void percolate(int x, int y) {
    grid[x][y] = 1;
    numDrops++;
    if (countAdjDrops(x, y) >= THRESHOLD) {
        grid[x][y] = 0;
    } else {
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (i!= 0 || j!= 0) {
                    percolate(x+i, y+j);
                }
            }
        }
    }
}

int main() {
    initGrid();
    displayGrid();

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        if (!grid[x][y]) {
            percolate(x, y);
        }
    }

    displayGrid();

    printf("Total drops: %d\n", numDrops);

    return 0;
}