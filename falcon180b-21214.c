//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000

int grid[ROWS][COLS];
int num_drops;

void init_grid() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void percolate() {
    int i, j, k, count = 0;
    for (i = 1; i < ROWS - 1; i++) {
        for (j = 1; j < COLS - 1; j++) {
            if (grid[i][j] == 1) {
                count = 0;
                if (grid[i - 1][j] == 1) {
                    count++;
                }
                if (grid[i + 1][j] == 1) {
                    count++;
                }
                if (grid[i][j - 1] == 1) {
                    count++;
                }
                if (grid[i][j + 1] == 1) {
                    count++;
                }
                if (count == 1) {
                    grid[i][j] = 0;
                }
            }
        }
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    init_grid();
    num_drops = 0;
    while (num_drops < DROPS) {
        int i, j;
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (grid[i][j] == 0 && rand() % 2 == 1) {
                    grid[i][j] = 1;
                    num_drops++;
                }
            }
        }
        percolate();
        print_grid();
    }
    return 0;
}