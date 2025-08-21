//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROP_RATE 0.5
#define NUM_DROPS 1000

int grid[SIZE][SIZE];
int num_dropped = 0;

void init() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void drop() {
    int i = rand() % SIZE;
    int j = rand() % SIZE;
    while (grid[i][j] == 1 || grid[i][j] == -1) {
        i = rand() % SIZE;
        j = rand() % SIZE;
    }
    grid[i][j] = -1;
    num_dropped++;
}

int count_neighbors(int i, int j) {
    int count = 0;
    if (i > 0 && grid[i - 1][j] == 1) count++;
    if (i < SIZE - 1 && grid[i + 1][j] == 1) count++;
    if (j > 0 && grid[i][j - 1] == 1) count++;
    if (j < SIZE - 1 && grid[i][j + 1] == 1) count++;
    return count;
}

void percolate() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == -1) {
                int neighbors = count_neighbors(i, j);
                if (neighbors == 0) {
                    grid[i][j] = 0;
                } else if (neighbors == 1) {
                    grid[i][j] = 1;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    while (num_dropped < NUM_DROPS) {
        drop();
        percolate();
        printf("Dropped %d out of %d drops.\n", num_dropped, NUM_DROPS);
    }
    return 0;
}