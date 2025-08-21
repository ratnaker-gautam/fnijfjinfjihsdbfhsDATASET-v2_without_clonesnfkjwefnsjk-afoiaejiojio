//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 3

int grid[ROWS][COLS];
int drops;

void init() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
    drops = 0;
}

void percolate() {
    int x, y, dx, dy;
    for (int i = 0; i < drops; i++) {
        x = rand() % ROWS;
        y = rand() % COLS;
        dx = (rand() % 2)? 1 : -1;
        dy = (rand() % 2)? 1 : -1;
        while (x >= 0 && x < ROWS && y >= 0 && y < COLS && grid[x][y] == 0) {
            grid[x][y] = 1;
            x += dx;
            y += dy;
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
    percolate();
    print_grid();
    return 0;
}