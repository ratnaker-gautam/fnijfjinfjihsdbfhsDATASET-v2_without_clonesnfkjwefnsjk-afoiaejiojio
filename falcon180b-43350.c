//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROPS 1000

int grid[SIZE][SIZE];
int num_drops;

void init() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
    num_drops = 0;
}

void drop() {
    int x = rand() % SIZE;
    int y = rand() % SIZE;
    if (grid[x][y] == 0) {
        grid[x][y] = 1;
        num_drops++;
    }
}

void percolate() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                if (i > 0 && grid[i-1][j] == 0) {
                    grid[i-1][j] = 1;
                }
                if (i < SIZE-1 && grid[i+1][j] == 0) {
                    grid[i+1][j] = 1;
                }
                if (j > 0 && grid[i][j-1] == 0) {
                    grid[i][j-1] = 1;
                }
                if (j < SIZE-1 && grid[i][j+1] == 0) {
                    grid[i][j+1] = 1;
                }
            }
        }
    }
}

void print_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 0) {
                printf(".");
            } else {
                printf("X");
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    for (int i = 0; i < DROPS; i++) {
        drop();
    }
    percolate();
    print_grid();
    printf("Number of drops: %d\n", num_drops);
    return 0;
}