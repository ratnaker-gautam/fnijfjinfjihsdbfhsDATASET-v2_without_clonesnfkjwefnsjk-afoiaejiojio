//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define DROPS 100

int grid[SIZE][SIZE];
int num_drops;

void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y] == 1) count++;
    if (x < SIZE-1 && grid[x+1][y] == 1) count++;
    if (y > 0 && grid[x][y-1] == 1) count++;
    if (y < SIZE-1 && grid[x][y+1] == 1) count++;

    return count;
}

void percolate(int x, int y) {
    grid[x][y] = 1;
    num_drops++;

    if (x > 0 && grid[x-1][y] == 0) {
        percolate(x-1, y);
    }
    if (x < SIZE-1 && grid[x+1][y] == 0) {
        percolate(x+1, y);
    }
    if (y > 0 && grid[x][y-1] == 0) {
        percolate(x, y-1);
    }
    if (y < SIZE-1 && grid[x][y+1] == 0) {
        percolate(x, y+1);
    }
}

int main() {
    srand(time(NULL));
    init_grid();

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;

        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            num_drops++;

            if (x > 0 && grid[x-1][y] == 0) {
                percolate(x-1, y);
            }
            if (x < SIZE-1 && grid[x+1][y] == 0) {
                percolate(x+1, y);
            }
            if (y > 0 && grid[x][y-1] == 0) {
                percolate(x, y-1);
            }
            if (y < SIZE-1 && grid[x][y+1] == 0) {
                percolate(x, y+1);
            }
        }
    }

    printf("Total drops: %d\n", num_drops);

    return 0;
}