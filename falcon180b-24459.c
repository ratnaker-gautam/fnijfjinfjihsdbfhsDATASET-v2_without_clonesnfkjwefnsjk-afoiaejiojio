//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 3

int grid[ROWS][COLS];
int count = 0;
int threshold_reached = 0;

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_water() {
    int x = rand() % ROWS;
    int y = rand() % COLS;

    if (grid[x][y] == 0) {
        grid[x][y] = 1;
        count++;

        if (count == DROPS) {
            threshold_reached = 1;
        }
    }
}

void percolate() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                if (i > 0 && grid[i - 1][j] == 1) {
                    grid[i][j] = 0;
                    grid[i - 1][j] = 0;
                } else if (i < ROWS - 1 && grid[i + 1][j] == 1) {
                    grid[i][j] = 0;
                    grid[i + 1][j] = 0;
                } else if (j > 0 && grid[i][j - 1] == 1) {
                    grid[i][j] = 0;
                    grid[i][j - 1] = 0;
                } else if (j < COLS - 1 && grid[i][j + 1] == 1) {
                    grid[i][j] = 0;
                    grid[i][j + 1] = 0;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));

    init_grid();

    for (int i = 0; i < DROPS; i++) {
        add_water();
    }

    while (!threshold_reached) {
        percolate();
    }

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

    return 0;
}