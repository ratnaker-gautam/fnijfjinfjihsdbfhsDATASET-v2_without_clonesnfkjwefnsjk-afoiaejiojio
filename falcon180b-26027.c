//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000

int grid[ROWS][COLS];
int drops;

void init_grid() {
    int i, j;
    for (i = 0; i < ROWS; ++i) {
        for (j = 0; j < COLS; ++j) {
            grid[i][j] = 0;
        }
    }
}

void percolate(int r, int c) {
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS)
        return;
    if (grid[r][c] == 1) {
        grid[r][c] = 2;
        percolate(r - 1, c);
        percolate(r + 1, c);
        percolate(r, c - 1);
        percolate(r, c + 1);
    }
}

void simulate() {
    int i, j;
    for (i = 0; i < ROWS; ++i) {
        for (j = 0; j < COLS; ++j) {
            if (grid[i][j] == 0) {
                grid[i][j] = 1;
                ++drops;
            }
        }
    }
}

int main(int argc, char *argv[]) {
    srand(time(NULL));
    init_grid();
    for (drops = 0; drops < DROPS; ++drops) {
        simulate();
        printf("Drops: %d\n", drops);
        for (int i = 0; i < ROWS; ++i) {
            for (int j = 0; j < COLS; ++j) {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }
        fflush(stdout);
        if (drops % 100 == 0) {
            system("clear");
        }
    }
    return 0;
}