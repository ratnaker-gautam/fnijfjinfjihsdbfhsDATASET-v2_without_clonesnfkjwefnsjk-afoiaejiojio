//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_COUNT 1000
#define RANDOM_SEED 1234

int percolation(int grid[CELL_COUNT][CELL_COUNT]) {
    int visited[CELL_COUNT][CELL_COUNT];
    int num_connected_components = 0;

    for (int i = 0; i < CELL_COUNT; i++) {
        for (int j = 0; j < CELL_COUNT; j++) {
            visited[i][j] = 0;
        }
    }

    srand(RANDOM_SEED);

    for (int i = 0; i < CELL_COUNT; i++) {
        for (int j = 0; j < CELL_COUNT; j++) {
            if (rand() % 100 < 50) {
                visited[i][j] = 1;
            }
        }
    }

    for (int i = 0; i < CELL_COUNT; i++) {
        for (int j = 0; j < CELL_COUNT; j++) {
            if (visited[i][j] == 1) {
                continue;
            }

            int num_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 && l == 0) {
                        continue;
                    }
                    int neighbor_i = i + k;
                    int neighbor_j = j + l;
                    if (neighbor_i < 0 || neighbor_i >= CELL_COUNT || neighbor_j < 0 || neighbor_j >= CELL_COUNT) {
                        continue;
                    }
                    if (visited[neighbor_i][neighbor_j] == 1) {
                        num_neighbors++;
                    }
                }
            }

            if (num_neighbors == 0) {
                num_connected_components++;
            }
        }
    }

    return num_connected_components;
}

int main() {
    int grid[CELL_COUNT][CELL_COUNT];
    int num_connected_components = percolation(grid);
    printf("Number of connected components: %d\n", num_connected_components);
    return 0;
}