//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 20
#define MAX_COLS 30
#define MAX_SEEDS 10

int grid[MAX_ROWS][MAX_COLS];
int num_seeds;

void init_grid() {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_seed(int x, int y) {
    grid[x][y] = 1;
    num_seeds++;
}

void percolate() {
    int i, j;
    for (i = 0; i < num_seeds; i++) {
        int seed_x = rand() % MAX_ROWS;
        int seed_y = rand() % MAX_COLS;
        while (grid[seed_x][seed_y] == 1) {
            seed_x = rand() % MAX_ROWS;
            seed_y = rand() % MAX_COLS;
        }
        add_seed(seed_x, seed_y);
    }
}

void display_grid() {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    int i;
    for (i = 0; i < MAX_SEEDS; i++) {
        add_seed(rand() % MAX_ROWS, rand() % MAX_COLS);
    }
    percolate();
    display_grid();
    return 0;
}