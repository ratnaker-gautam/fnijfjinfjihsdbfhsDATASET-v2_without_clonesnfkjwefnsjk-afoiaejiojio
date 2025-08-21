//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100 // Size of the grid
#define DENSITY 0.5 // Density of the grid
#define NUM_RUNS 10 // Number of runs

int grid[SIZE][SIZE]; // Grid to represent the percolation
int num_clusters = 0; // Number of clusters

void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_cluster(int x, int y) {
    int cluster_size = 0;
    int i, j;
    if (x < 0 || y < 0 || x >= SIZE || y >= SIZE) {
        return;
    }
    if (grid[x][y] == 1) {
        return;
    }
    grid[x][y] = 1;
    num_clusters++;
    cluster_size = 1;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i == 0 && j == 0) || (x + i < 0 || x + i >= SIZE || y + j < 0 || y + j >= SIZE)) {
                continue;
            }
            if (grid[x + i][y + j] == 0 && rand() % 100 < DENSITY * 100) {
                add_cluster(x + i, y + j);
                cluster_size += 1;
            }
        }
    }
    if (cluster_size > 0) {
        printf("Cluster of size %d at (%d, %d)\n", cluster_size, x, y);
    }
}

void percolation_simulation() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
    int count = 0;
    while (num_clusters < SIZE * SIZE) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        add_cluster(x, y);
        count++;
        if (count == SIZE * SIZE) {
            break;
        }
    }
}

int main() {
    for (int i = 0; i < NUM_RUNS; i++) {
        percolation_simulation();
        printf("Run %d: %d clusters\n", i + 1, num_clusters);
    }
    return 0;
}