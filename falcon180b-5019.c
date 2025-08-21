//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500

int grid[ROWS][COLS];
int drops = 0;

void init_grid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_drop(int x, int y) {
    grid[y][x] = 1;
    drops++;
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[y][x-1] == 1) count++;
    if (y > 0 && grid[y-1][x] == 1) count++;
    if (x < COLS-1 && grid[y][x+1] == 1) count++;
    if (y < ROWS-1 && grid[y+1][x] == 1) count++;
    return count;
}

void percolate() {
    int i, j, count;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                count = count_neighbors(j, i);
                if (count == 0) {
                    grid[i][j] = 0;
                    drops--;
                }
            }
        }
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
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
    srand(time(NULL));
    init_grid();
    int x, y;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % COLS;
        y = rand() % ROWS;
        add_drop(x, y);
    }
    while (drops > 0) {
        percolate();
        print_grid();
        printf("Drops left: %d\n", drops);
    }
    return 0;
}