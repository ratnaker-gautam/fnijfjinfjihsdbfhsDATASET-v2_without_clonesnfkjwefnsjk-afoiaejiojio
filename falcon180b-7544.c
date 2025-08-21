//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define DROPS 1000
#define PROB 0.5

int grid[SIZE][SIZE];
int num_drops;

void init() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
    num_drops = 0;
}

void percolate() {
    int x, y, count = 0;
    while (count < DROPS) {
        x = rand() % SIZE;
        y = rand() % SIZE;
        if (grid[x][y] == 0 && rand() % 100 < PROB * 100) {
            grid[x][y] = 1;
            count++;
            num_drops++;
        }
    }
}

void print_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    percolate();
    print_grid();
    printf("Number of drops: %d\n", num_drops);
    return 0;
}