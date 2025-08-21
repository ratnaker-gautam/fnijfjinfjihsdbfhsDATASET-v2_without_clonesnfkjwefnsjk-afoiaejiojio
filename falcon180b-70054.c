//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROPS 1000
#define RAND_MAX 1000

int grid[SIZE][SIZE];
int drops = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x - 1][y] == 1) {
        count++;
    }
    if (x < SIZE - 1 && grid[x + 1][y] == 1) {
        count++;
    }
    if (y > 0 && grid[x][y - 1] == 1) {
        count++;
    }
    if (y < SIZE - 1 && grid[x][y + 1] == 1) {
        count++;
    }
    return count;
}

void percolate(int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return;
    }
    if (grid[x][y] == 1) {
        grid[x][y] = 2;
        drops++;
    } else if (grid[x][y] == 0) {
        grid[x][y] = 1;
    }
}

int main() {
    init();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        percolate(x, y);
    }
    printf("Drops: %d\n", drops);
    return 0;
}