//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 5000

int grid[ROWS][COLS];
int num_drops;

void init() {
    srand(time(0));
    num_drops = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void drop() {
    int r = rand() % ROWS;
    int c = rand() % COLS;
    if (grid[r][c] == 0) {
        grid[r][c] = 1;
        num_drops++;
    }
}

void percolate() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                if (i > 0 && grid[i-1][j] == 1) {
                    grid[i][j] = 0;
                    grid[i-1][j] = 0;
                } else if (i < ROWS-1 && grid[i+1][j] == 1) {
                    grid[i][j] = 0;
                    grid[i+1][j] = 0;
                } else if (j > 0 && grid[i][j-1] == 1) {
                    grid[i][j] = 0;
                    grid[i][j-1] = 0;
                } else if (j < COLS-1 && grid[i][j+1] == 1) {
                    grid[i][j] = 0;
                    grid[i][j+1] = 0;
                }
            }
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    for (int i = 0; i < DROPS; i++) {
        drop();
        percolate();
    }
    print_grid();
    return 0;
}