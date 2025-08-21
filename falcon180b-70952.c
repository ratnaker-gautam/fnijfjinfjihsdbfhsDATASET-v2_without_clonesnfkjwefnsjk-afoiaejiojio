//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define DROPS 1000
#define RATE 0.5

int grid[SIZE][SIZE];
int drops;

void init() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
    drops = 0;
}

void add_drop() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        j = rand() % SIZE;
        if (grid[i][j] == 0) {
            grid[i][j] = 1;
            drops++;
            break;
        }
    }
}

void percolate() {
    int i, j, k, count = 0;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                count++;
                if (i > 0 && grid[i - 1][j] == 1) {
                    grid[i - 1][j] = 2;
                }
                if (i < SIZE - 1 && grid[i + 1][j] == 1) {
                    grid[i + 1][j] = 2;
                }
                if (j > 0 && grid[i][j - 1] == 1) {
                    grid[i][j - 1] = 2;
                }
                if (j < SIZE - 1 && grid[i][j + 1] == 1) {
                    grid[i][j + 1] = 2;
                }
            }
        }
    }
    if (count > 0) {
        printf("Percolation at %d drops\n", drops);
    }
}

int main() {
    srand(time(NULL));
    init();
    int i;
    for (i = 0; i < DROPS; i++) {
        add_drop();
    }
    percolate();
    return 0;
}