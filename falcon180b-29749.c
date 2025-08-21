//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define P 0.8

int grid[N][N];
int num_filled;

void init_grid() {
    srand(time(NULL));
    num_filled = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = rand() % 2;
            if (grid[i][j] == 1) {
                num_filled++;
            }
        }
    }
    printf("Initial grid:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    printf("Number of filled cells: %d\n", num_filled);
}

void percolate() {
    int x, y;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 1) {
                int neighbors = 0;
                if (i > 0 && grid[i - 1][j] == 1) {
                    neighbors++;
                }
                if (i < N - 1 && grid[i + 1][j] == 1) {
                    neighbors++;
                }
                if (j > 0 && grid[i][j - 1] == 1) {
                    neighbors++;
                }
                if (j < N - 1 && grid[i][j + 1] == 1) {
                    neighbors++;
                }
                if (neighbors < 2) {
                    grid[i][j] = 0;
                }
            }
        }
    }
    printf("Grid after percolation:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    printf("Number of filled cells: %d\n", num_filled);
}

int main() {
    init_grid();
    int num_steps = 0;
    while (num_filled > 0) {
        percolate();
        num_steps++;
    }
    printf("Number of steps: %d\n", num_steps);
    return 0;
}