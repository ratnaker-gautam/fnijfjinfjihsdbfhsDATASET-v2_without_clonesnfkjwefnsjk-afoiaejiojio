//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 3

int grid[ROWS][COLS];
int numDrops;

void init() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
    numDrops = 0;
}

void drop() {
    int r = rand() % ROWS;
    int c = rand() % COLS;

    if (grid[r][c] == 0) {
        grid[r][c] = 1;
        numDrops++;
    }
}

void percolate() {
    int r, c, count = 0;

    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            if (grid[r][c] == 1) {
                count++;

                if (r > 0 && grid[r - 1][c] == 1) {
                    grid[r - 1][c] = 2;
                }

                if (r < ROWS - 1 && grid[r + 1][c] == 1) {
                    grid[r + 1][c] = 2;
                }

                if (c > 0 && grid[r][c - 1] == 1) {
                    grid[r][c - 1] = 2;
                }

                if (c < COLS - 1 && grid[r][c + 1] == 1) {
                    grid[r][c + 1] = 2;
                }
            }
        }
    }

    if (count > THRESHOLD) {
        printf("Percolation occurred at drop %d\n", numDrops);
        exit(0);
    }
}

int main() {
    init();

    for (int i = 0; i < DROPS; i++) {
        drop();
    }

    percolate();

    return 0;
}