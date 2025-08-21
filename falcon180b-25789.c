//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500 // Number of drops
#define THRESHOLD 3 // Percolation threshold

int grid[ROWS][COLS]; // The grid
int numDrops; // Number of drops so far

void initGrid() {
    int i, j;
    srand(time(NULL));

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2; // Randomly assign 0 or 1 to each cell
        }
    }
}

void printGrid() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int i, j, k;
    int count = 0; // Count the number of neighbors that are wet

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                count = 0;

                if (i > 0 && grid[i - 1][j] == 1) {
                    count++;
                }

                if (i < ROWS - 1 && grid[i + 1][j] == 1) {
                    count++;
                }

                if (j > 0 && grid[i][j - 1] == 1) {
                    count++;
                }

                if (j < COLS - 1 && grid[i][j + 1] == 1) {
                    count++;
                }

                if (count < THRESHOLD) {
                    grid[i][j] = 0;
                }
            }
        }
    }
}

void drop() {
    int i, j;

    i = rand() % ROWS;
    j = rand() % COLS;

    if (grid[i][j] == 0) {
        grid[i][j] = 1;
        numDrops++;
    }
}

int main() {
    initGrid();

    int i;

    for (i = 0; i < DROPS; i++) {
        drop();
        percolate();
        printGrid();
    }

    printf("Total drops: %d\n", numDrops);

    return 0;
}