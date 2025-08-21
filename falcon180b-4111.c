//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define DROPS 10000
#define PERCENTAGE 0.7

int grid[SIZE][SIZE];
int num_drops = 0;

void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y] == 1) {
        count++;
    }
    if (x < SIZE - 1 && grid[x+1][y] == 1) {
        count++;
    }
    if (y > 0 && grid[x][y-1] == 1) {
        count++;
    }
    if (y < SIZE - 1 && grid[x][y+1] == 1) {
        count++;
    }
    return count;
}

void percolate_drop(int x, int y) {
    grid[x][y] = 1;
    num_drops++;
    if (count_neighbors(x, y) == 0) {
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (grid[i][j] == 0 && rand() % 100 < PERCENTAGE * 100) {
                    grid[i][j] = 1;
                    num_drops++;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        percolate_drop(x, y);
        print_grid();
    }
    printf("Total drops: %d\n", num_drops);
    return 0;
}