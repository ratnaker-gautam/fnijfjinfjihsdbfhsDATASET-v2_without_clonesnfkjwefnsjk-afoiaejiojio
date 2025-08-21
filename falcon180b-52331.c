//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 10
#define DROP_RATE 0.5
#define INITIAL_DROPS 100

int grid[SIZE][SIZE];
int drops;

void initialize() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
    drops = INITIAL_DROPS;
}

void percolate() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] > 0 && rand() % 100 < DROP_RATE) {
                grid[i][j]--;
                drops--;
            }
        }
    }
}

void print_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] > 0) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    initialize();
    while (drops > 0) {
        percolate();
        printf("Drops remaining: %d\n", drops);
        print_grid();
        printf("\n");
    }
    return 0;
}