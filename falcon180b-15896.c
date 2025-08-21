//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50 // size of the grid
#define DROPS 500 // number of water drops
#define THRESHOLD 0.5 // threshold for percolation

int grid[SIZE][SIZE]; // the grid
int drops; // number of drops left
int percolated; // whether percolation has occurred

void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_drop(int x, int y) {
    grid[x][y] = 1;
    drops++;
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
    grid[x][y] = -1;
    drops--;
    if (drops == 0) {
        percolated = 1;
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        add_drop(x, y);
    }
    while (drops > 0) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        int neighbors = count_neighbors(x, y);
        if (neighbors == 0 && grid[x][y] == 1) {
            percolate(x, y);
        } else if (neighbors == 1 && grid[x][y] == 1) {
            grid[x][y] = 2; // mark as potential percolation site
        }
    }
    if (percolated) {
        printf("Percolation occurred!\n");
    } else {
        printf("No percolation occurred.\n");
    }
    return 0;
}