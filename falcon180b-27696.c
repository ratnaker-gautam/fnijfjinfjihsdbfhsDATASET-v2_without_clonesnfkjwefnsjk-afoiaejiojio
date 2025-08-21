//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 5000
#define THRESHOLD 3

int grid[ROWS][COLS];
int drops = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void percolate() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                if (i > 0 && grid[i-1][j] == 1) {
                    grid[i-1][j] = 0;
                }
                if (i < ROWS-1 && grid[i+1][j] == 1) {
                    grid[i+1][j] = 0;
                }
                if (j > 0 && grid[i][j-1] == 1) {
                    grid[i][j-1] = 0;
                }
                if (j < COLS-1 && grid[i][j+1] == 1) {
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
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    for (int i = 0; i < DROPS; i++) {
        int r = rand() % ROWS;
        int c = rand() % COLS;
        if (grid[r][c] == 0) {
            grid[r][c] = 1;
            drops++;
        }
    }
    printf("Dropped %d drops of water.\n", drops);
    percolate();
    print_grid();
    return 0;
}