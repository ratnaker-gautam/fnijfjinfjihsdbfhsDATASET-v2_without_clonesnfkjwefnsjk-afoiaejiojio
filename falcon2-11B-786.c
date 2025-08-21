//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define ROWS 100
#define COLS 100

typedef struct {
    int x;
    int y;
} coord;

int main(int argc, char *argv[]) {
    int rows, cols, i, j, k, n_active, n_clusters;
    coord coords[ROWS * COLS];
    int active[ROWS * COLS];

    // Initialize grid
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            coords[i * COLS + j].x = i;
            coords[i * COLS + j].y = j;
            active[i * COLS + j] = 0;
        }
    }

    // Seed random number generator
    srand(time(NULL));

    // Place black dots on grid
    for (k = 0; k < 1000; k++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        active[x * COLS + y] = 1;
    }

    // Find percolation clusters
    n_active = 0;
    n_clusters = 0;
    coord cluster_max;
    int cluster_size = 0;

    for (i = 0; i < ROWS * COLS; i++) {
        if (active[i]) {
            int visited[ROWS * COLS];
            memset(visited, 0, sizeof(visited));
            int x, y;

            for (x = -1; x <= 1; x++) {
                for (y = -1; y <= 1; y++) {
                    int neighbor_index = (i + x + ROWS) % ROWS * COLS + (j + y + COLS) % COLS;
                    if (neighbor_index >= 0 && neighbor_index < ROWS * COLS && visited[neighbor_index]) {
                        cluster_size++;
                    }
                    visited[neighbor_index] = 1;
                }
            }

            if (cluster_size > cluster_size) {
                cluster_size = cluster_size;
                cluster_max.x = coords[i].x;
                cluster_max.y = coords[i].y;
            }

            n_clusters++;
        }
    }

    printf("Number of active sites: %d\n", n_active);
    printf("Number of clusters: %d\n", n_clusters);
    printf("Coordinates of largest cluster: (%d, %d)\n", cluster_max.x, cluster_max.y);

    return 0;
}