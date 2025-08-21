//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000
#define MAX_ITER 10000
#define P 0.5
#define D 0.5

int grid[MAX_SIZE][MAX_SIZE];

void init_grid() {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void percolation_simulation() {
    int i, j, k, n, count = 0;
    int x[MAX_SIZE], y[MAX_SIZE];
    double r = sqrt(P / D);
    for (n = 1; n <= MAX_ITER; n++) {
        init_grid();
        srand(time(NULL));
        for (i = 0; i < MAX_SIZE; i++) {
            x[i] = rand() % MAX_SIZE;
            y[i] = rand() % MAX_SIZE;
        }
        for (i = 0; i < MAX_SIZE; i++) {
            for (j = 0; j < MAX_SIZE; j++) {
                if (grid[i][j] == 0) {
                    if (count < MAX_SIZE) {
                        x[count] = i;
                        y[count] = j;
                        count++;
                    }
                }
            }
        }
        for (k = 0; k < count; k++) {
            i = x[k];
            j = y[k];
            if (i > 0 && grid[i-1][j] == 0) {
                grid[i][j] = 1;
            }
            if (i < MAX_SIZE-1 && grid[i+1][j] == 0) {
                grid[i][j] = 1;
            }
            if (j > 0 && grid[i][j-1] == 0) {
                grid[i][j] = 1;
            }
            if (j < MAX_SIZE-1 && grid[i][j+1] == 0) {
                grid[i][j] = 1;
            }
        }
        for (i = 0; i < MAX_SIZE; i++) {
            for (j = 0; j < MAX_SIZE; j++) {
                if (grid[i][j] == 0) {
                    grid[i][j] = 1;
                }
            }
        }
    }
}

int main() {
    percolation_simulation();
    return 0;
}