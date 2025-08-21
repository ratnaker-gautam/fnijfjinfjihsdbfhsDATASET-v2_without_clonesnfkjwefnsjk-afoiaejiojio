//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define DROPS 100
#define PROBABILITY 0.5

int grid[SIZE][SIZE];
int num_filled = 0;

void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void draw_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate(int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return;
    }

    if (grid[x][y] == 1) {
        num_filled++;
    }

    if (x > 0 && grid[x - 1][y] == 0) {
        grid[x - 1][y] = 1;
        percolate(x - 1, y);
    }

    if (x < SIZE - 1 && grid[x + 1][y] == 0) {
        grid[x + 1][y] = 1;
        percolate(x + 1, y);
    }

    if (y > 0 && grid[x][y - 1] == 0) {
        grid[x][y - 1] = 1;
        percolate(x, y - 1);
    }

    if (y < SIZE - 1 && grid[x][y + 1] == 0) {
        grid[x][y + 1] = 1;
        percolate(x, y + 1);
    }
}

int main() {
    srand(time(NULL));

    init_grid();

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;

        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            percolate(x, y);
        }
    }

    printf("Total filled: %d\n", num_filled);

    draw_grid();

    return 0;
}