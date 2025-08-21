//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000
#define MAX_DROPS 1000

int grid[MAX_SIZE][MAX_SIZE];
int num_drops;
int num_filled;

void initialize() {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            grid[i][j] = 0;
        }
    }
    num_drops = 0;
    num_filled = 0;
}

void drop(int x, int y) {
    if (x < 0 || y < 0 || x >= MAX_SIZE || y >= MAX_SIZE) {
        return;
    }
    grid[x][y] = 1;
    num_filled++;
    if (num_filled == MAX_SIZE * MAX_SIZE) {
        printf("Percolation threshold reached!\n");
        exit(0);
    }
}

void check_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y] == 1) {
        count++;
    }
    if (x < MAX_SIZE - 1 && grid[x+1][y] == 1) {
        count++;
    }
    if (y > 0 && grid[x][y-1] == 1) {
        count++;
    }
    if (y < MAX_SIZE - 1 && grid[x][y+1] == 1) {
        count++;
    }
    if (count == 0) {
        grid[x][y] = 0;
        num_filled--;
    }
}

void percolate_step() {
    int x, y;
    srand(time(NULL));
    for (int i = 0; i < MAX_DROPS; i++) {
        x = rand() % MAX_SIZE;
        y = rand() % MAX_SIZE;
        if (grid[x][y] == 0) {
            drop(x, y);
        }
    }
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (grid[i][j] == 1) {
                check_neighbors(i, j);
            }
        }
    }
}

int main() {
    initialize();
    percolate_step();
    printf("Percolation threshold reached in %d drops.\n", num_drops);
    return 0;
}