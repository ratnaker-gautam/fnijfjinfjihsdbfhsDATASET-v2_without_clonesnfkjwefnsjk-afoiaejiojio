//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100 // size of the grid
#define DROPS 500 // number of drops

int grid[SIZE][SIZE]; // the grid
int drops; // number of drops so far

// initialize the grid with walls
void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 1; // 1 = wall
        }
    }
}

// check if a cell is open
int is_open(int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return 0;
    }
    return grid[x][y] == 0;
}

// check if a cell is full
int is_full(int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return 0;
    }
    return grid[x][y] == 2;
}

// add a drop to the grid
void add_drop(int x, int y) {
    if (is_open(x, y)) {
        grid[x][y] = 2; // 2 = full
        drops++;
    }
}

// simulate one drop
void simulate_drop(int x, int y) {
    int dx = 0;
    int dy = 1;

    while (is_open(x, y)) {
        add_drop(x, y);
        x += dx;
        y += dy;
    }
}

// simulate all drops
void simulate() {
    srand(time(NULL));

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;

        simulate_drop(x, y);
    }
}

// print the grid
void print_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else if (grid[i][j] == 2) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    init_grid();
    simulate();
    print_grid();

    printf("Total drops: %d\n", drops);

    return 0;
}