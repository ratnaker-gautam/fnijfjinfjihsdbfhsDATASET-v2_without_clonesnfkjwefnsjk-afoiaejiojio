//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define DROPS 100

int grid[SIZE][SIZE];
int drops;

void init() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
    drops = 0;
}

void percolate() {
    int i, j, k, count = 0;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                count = 0;
                if (i > 0 && grid[i - 1][j] == 1)
                    count++;
                if (i < SIZE - 1 && grid[i + 1][j] == 1)
                    count++;
                if (j > 0 && grid[i][j - 1] == 1)
                    count++;
                if (j < SIZE - 1 && grid[i][j + 1] == 1)
                    count++;
                if (count!= 1) {
                    grid[i][j] = 0;
                }
            }
        }
    }
}

void drop() {
    int i, j;
    i = rand() % SIZE;
    j = rand() % SIZE;
    if (grid[i][j] == 0) {
        grid[i][j] = 1;
        drops++;
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int i;
    init();
    for (i = 0; i < DROPS; i++) {
        drop();
        percolate();
        print_grid();
        printf("Drops: %d\n", drops);
    }
    return 0;
}