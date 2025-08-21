//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000
#define DROP_PCT 0.5

int grid[SIZE][SIZE];
int num_dropped;

void init_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void drop_water(int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return;
    }
    grid[y][x] = 1;
    num_dropped++;
}

void percolate() {
    int i, j, k, count = 0;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                if (i > 0 && grid[i-1][j] == 1) {
                    grid[i][j] = 0;
                    grid[i-1][j] = 0;
                    count++;
                }
                if (j > 0 && grid[i][j-1] == 1) {
                    grid[i][j] = 0;
                    grid[i][j-1] = 0;
                    count++;
                }
                if (i < SIZE-1 && grid[i+1][j] == 1) {
                    grid[i][j] = 0;
                    grid[i+1][j] = 0;
                    count++;
                }
                if (j < SIZE-1 && grid[i][j+1] == 1) {
                    grid[i][j] = 0;
                    grid[i][j+1] = 0;
                    count++;
                }
            }
        }
    }
    printf("Dropped %d water droplets.\n", num_dropped);
    printf("Percolation complete. %d water droplets reached the bottom.\n", count);
}

int main() {
    int i, j, x, y, droplets = 0;
    srand(time(NULL));
    init_grid();
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (rand() % 100 < DROP_PCT) {
                drop_water(i, j);
                droplets++;
            }
        }
    }
    printf("Dropped %d water droplets.\n", droplets);
    percolate();
    return 0;
}