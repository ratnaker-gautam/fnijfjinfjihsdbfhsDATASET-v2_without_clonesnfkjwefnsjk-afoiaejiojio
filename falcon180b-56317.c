//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define DROPS 200
#define THRESHOLD 3

int grid[ROWS][COLS];
int num_drops;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_drop() {
    int x = rand() % ROWS;
    int y = rand() % COLS;
    if (grid[x][y] == 0) {
        grid[x][y] = 1;
        num_drops++;
    }
}

void percolate() {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                if (i > 0 && grid[i-1][j] == 1) {
                    grid[i][j] = 0;
                    grid[i-1][j] = 0;
                    count++;
                } else if (i < ROWS-1 && grid[i+1][j] == 1) {
                    grid[i][j] = 0;
                    grid[i+1][j] = 0;
                    count++;
                } else if (j > 0 && grid[i][j-1] == 1) {
                    grid[i][j] = 0;
                    grid[i][j-1] = 0;
                    count++;
                } else if (j < COLS-1 && grid[i][j+1] == 1) {
                    grid[i][j] = 0;
                    grid[i][j+1] = 0;
                    count++;
                }
            }
        }
    }
    if (count > 0) {
        printf("Percolation at %d drops\n", num_drops + 1);
    }
}

int main() {
    init_grid();
    for (int i = 0; i < DROPS; i++) {
        add_drop();
        percolate();
    }
    return 0;
}