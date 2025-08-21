//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define TOP 0
#define BOTTOM 1
#define LEFT 2
#define RIGHT 3
#define FREE 4

int grid[SIZE][SIZE];
int num_filled;
int num_empty;

void init_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = FREE;
        }
    }
    num_filled = 0;
    num_empty = SIZE * SIZE;
}

void display_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == FREE) {
                printf(".");
            } else {
                printf("X");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int i, j, k;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == FREE) {
                grid[i][j] = TOP;
                num_filled++;
                num_empty--;
            }
        }
    }
    while (num_empty > 0) {
        srand(time(NULL));
        i = rand() % SIZE;
        j = rand() % SIZE;
        if (grid[i][j] == FREE) {
            grid[i][j] = TOP;
            num_filled++;
            num_empty--;
        }
    }
}

int main() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = FREE;
        }
    }
    percolate();
    display_grid();
    return 0;
}