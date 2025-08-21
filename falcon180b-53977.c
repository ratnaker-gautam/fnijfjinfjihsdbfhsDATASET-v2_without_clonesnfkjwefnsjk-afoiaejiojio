//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define DROPS 100
#define PROB 0.5

int grid[SIZE][SIZE];

void init() {
    int i, j;
    for (i = 0; i < SIZE; ++i) {
        for (j = 0; j < SIZE; ++j) {
            grid[i][j] = 0;
        }
    }
}

void percolate() {
    int i, j, k;
    for (i = 0; i < SIZE; ++i) {
        for (j = 0; j < SIZE; ++j) {
            if (grid[i][j] == 1) {
                if (i > 0 && grid[i - 1][j] == 0) {
                    grid[i - 1][j] = 1;
                }
                if (j > 0 && grid[i][j - 1] == 0) {
                    grid[i][j - 1] = 1;
                }
                if (i < SIZE - 1 && grid[i + 1][j] == 0) {
                    grid[i + 1][j] = 1;
                }
                if (j < SIZE - 1 && grid[i][j + 1] == 0) {
                    grid[i][j + 1] = 1;
                }
            }
        }
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < SIZE; ++i) {
        for (j = 0; j < SIZE; ++j) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));
    init();
    int drops = 0;
    while (drops < DROPS) {
        int i = rand() % SIZE;
        int j = rand() % SIZE;
        if (grid[i][j] == 0 && rand() % 100 < PROB * 100) {
            grid[i][j] = 1;
            ++drops;
        }
    }
    percolate();
    print_grid();
    return 0;
}