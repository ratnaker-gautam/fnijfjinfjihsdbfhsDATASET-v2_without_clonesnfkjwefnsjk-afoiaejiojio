//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500
#define THRESHOLD 3
#define POROSITY 0.5

int grid[ROWS][COLS];
int numDrops = 0;

void initGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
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

void percolate() {
    int x, y;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                int count = 0;
                if (i > 0 && grid[i-1][j] == 1) {
                    count++;
                }
                if (i < ROWS-1 && grid[i+1][j] == 1) {
                    count++;
                }
                if (j > 0 && grid[i][j-1] == 1) {
                    count++;
                }
                if (j < COLS-1 && grid[i][j+1] == 1) {
                    count++;
                }

                if (count > THRESHOLD) {
                    grid[i][j] = 0;
                    numDrops--;
                }
            }
        }
    }
}

void printGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    srand(time(0));
    initGrid();

    for (int i = 0; i < DROPS; i++) {
        addDrop();
    }

    int drops = DROPS;
    while (drops > 0) {
        percolate();
        printGrid();
        drops--;
    }

    printf("Total Drops: %d\n", numDrops);
    return 0;
}