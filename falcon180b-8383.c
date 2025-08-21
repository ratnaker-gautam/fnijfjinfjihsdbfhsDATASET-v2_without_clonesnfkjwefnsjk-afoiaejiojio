//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define DROPS 1000

int grid[ROWS][COLS];
int num_drops;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    num_drops = 0;
}

void drop() {
    int r = rand() % ROWS;
    int c = rand() % COLS;

    if (grid[r][c] == 0 && r > 0 && grid[r-1][c] == 1) {
        grid[r][c] = 1;
        grid[r-1][c] = 0;
        num_drops++;
    }
}

void percolate() {
    int r, c;

    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            if (grid[r][c] == 1) {
                if (r > 0 && grid[r-1][c] == 1) {
                    grid[r][c] = 0;
                    grid[r-1][c] = 0;
                } else if (c > 0 && grid[r][c-1] == 1) {
                    grid[r][c] = 0;
                    grid[r][c-1] = 0;
                }
            }
        }
    }
}

void print_grid() {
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

int main() {
    init_grid();

    for (int i = 0; i < DROPS; i++) {
        drop();
        percolate();
        print_grid();
    }

    printf("Total drops: %d\n", num_drops);

    return 0;
}