//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define N_STEPS 1000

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
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y, count = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }
    if (count == 0) {
        printf("No percolation after %d steps\n", N_STEPS);
        exit(0);
    }
}

void add_drop(int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return;
    }
    if (grid[x][y] == 0) {
        grid[x][y] = 1;
        num_filled++;
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < N_STEPS; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        add_drop(x, y);
        draw_grid();
        if (num_filled == SIZE * SIZE) {
            percolate();
            break;
        }
    }
    return 0;
}