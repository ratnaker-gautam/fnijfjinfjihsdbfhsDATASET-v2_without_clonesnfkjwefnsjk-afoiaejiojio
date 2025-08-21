//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Define parameters
    int num_rows = 10;
    int num_cols = 10;
    int num_particles = 1000;

    // Initialize grid
    int grid[num_rows][num_cols];
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_cols; j++) {
            grid[i][j] = 0;
        }
    }

    // Seed random number generator
    srand(time(NULL));

    // Generate random particles
    for (int i = 0; i < num_particles; i++) {
        int x = rand() % num_rows;
        int y = rand() % num_cols;
        grid[x][y] = 1;
    }

    // Run percolation simulation
    int num_clusters = 0;
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_cols; j++) {
            int neighbors = 0;
            for (int k = -1; k <= 1; k += 2) {
                for (int l = -1; l <= 1; l += 2) {
                    if (k!= 0 || l!= 0) {
                        if (i + k >= 0 && i + k < num_rows && j + l >= 0 && j + l < num_cols) {
                            if (grid[i + k][j + l] == 1) {
                                neighbors++;
                            }
                        }
                    }
                }
            }
            if (grid[i][j] == 1 && neighbors >= 4) {
                num_clusters++;
                grid[i][j] = 0;
            }
        }
    }

    // Output results
    printf("Number of clusters: %d\n", num_clusters);
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_cols; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}