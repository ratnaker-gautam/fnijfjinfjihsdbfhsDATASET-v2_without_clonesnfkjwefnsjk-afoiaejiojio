//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define SQUARES (SIZE * SIZE)
#define DROPS (SQUARES / 2)
#define FULL 1
#define EMPTY 0

int grid[SIZE][SIZE];

void init() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
}

void display() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void drop() {
    int i, j, k, count = 0;
    while (count < DROPS) {
        i = rand() % SIZE;
        j = rand() % SIZE;
        k = 0;
        while (k < SIZE && grid[i][j + k] == EMPTY) {
            grid[i][j + k] = FULL;
            k++;
        }
        if (k == SIZE) {
            count++;
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    drop();
    display();
    return 0;
}