//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 100
#define NUM_ITER 10000
#define THRESHOLD 0.5

int grid[MAX_SIZE][MAX_SIZE];
int size;
int num_filled;

void init_grid() {
    srand(time(NULL));
    size = rand() % MAX_SIZE + 1;
    num_filled = 0;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            grid[i][j] = 0;
        }
    }
}

void percolate() {
    int x, y;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (grid[i][j] == 1) {
                x = rand() % 3 - 1 + i;
                y = rand() % 3 - 1 + j;
                if (x >= 0 && x < size && y >= 0 && y < size && grid[x][y] == 0) {
                    grid[x][y] = 1;
                    num_filled++;
                }
            }
        }
    }
}

int main() {
    init_grid();
    for (int i = 0; i < NUM_ITER; i++) {
        percolate();
        printf("Iteration %d: %d%% filled\n", i, (int)round(100.0 * num_filled / (size * size)));
        if (num_filled >= THRESHOLD * size * size) {
            break;
        }
    }
    return 0;
}