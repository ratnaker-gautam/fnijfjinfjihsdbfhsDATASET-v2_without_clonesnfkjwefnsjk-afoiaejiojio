//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

int grid[ROWS][COLS];
int num_filled;

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void display_grid() {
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
}

void percolate() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                if (i > 0 && grid[i-1][j] == 0) {
                    grid[i-1][j] = 1;
                    num_filled++;
                }
                if (i < ROWS-1 && grid[i+1][j] == 0) {
                    grid[i+1][j] = 1;
                    num_filled++;
                }
                if (j > 0 && grid[i][j-1] == 0) {
                    grid[i][j-1] = 1;
                    num_filled++;
                }
                if (j < COLS-1 && grid[i][j+1] == 0) {
                    grid[i][j+1] = 1;
                    num_filled++;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (rand() % 2 == 0) {
                grid[i][j] = 1;
                num_filled++;
            }
        }
    }
    display_grid();
    percolate();
    display_grid();
    printf("Number of filled cells: %d\n", num_filled);
    return 0;
}