//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define GRID_SIZE 100

int main() {
    // Initialize grid with all cells being unoccupied
    int grid[GRID_SIZE][GRID_SIZE];
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }

    // Choose a random number of cells to be occupied
    int num_occupied = (rand() % (GRID_SIZE * GRID_SIZE)) + 1;

    // Simulate percolation by filling in the occupied cells
    srand(time(NULL));
    int occupied_cell = 0;
    while (occupied_cell < num_occupied) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            occupied_cell++;
        }
    }

    // Check for the existence of a percolating cluster
    int num_clusters = 0;
    int max_cluster_size = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] == 1) {
                if (i == 0 || grid[i - 1][j] == 1) {
                    int cluster_size = 1;
                    for (int k = i; k < GRID_SIZE; k++) {
                        if (grid[k][j] == 1) {
                            cluster_size++;
                            if (k == GRID_SIZE - 1) {
                                if (cluster_size > max_cluster_size) {
                                    max_cluster_size = cluster_size;
                                }
                            }
                        }
                    }
                    num_clusters++;
                }
            }
        }
    }

    // Print the results
    printf("Percolation simulation with %d occupied cells and %d clusters.\n", num_occupied, num_clusters);
    printf("Largest cluster size: %d\n", max_cluster_size);

    // Clean up memory
    for (int i = 0; i < GRID_SIZE; i++) {
        free(grid[i]);
    }
    free(grid);

    return 0;
}