//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char **argv) {
    // Set seed for random number generator
    srand(time(NULL));

    // Parameters for percolation simulation
    int grid_size = 20;
    float percolation_probability = 0.5;

    // Create an empty grid of 0s and 1s
    int grid[grid_size][grid_size];
    for (int i = 0; i < grid_size; i++) {
        for (int j = 0; j < grid_size; j++) {
            grid[i][j] = 0;
        }
    }

    // Simulate percolation
    for (int i = 0; i < 100000; i++) {
        // Choose a random node
        int x = rand() % grid_size;
        int y = rand() % grid_size;

        // Choose a random direction
        int dx = (rand() % 2)? 1 : -1;
        int dy = (rand() % 2)? 1 : -1;

        // Move in the chosen direction until a wall is reached
        while (x + dx >= 0 && x + dx < grid_size && y + dy >= 0 && y + dy < grid_size && grid[x + dx][y + dy] == 0) {
            x += dx;
            y += dy;
        }

        // Flip the node and its neighbors
        if (rand() % 2 == 0) {
            grid[x][y] = 1;
            for (int k = -1; k < 2; k++) {
                for (int l = -1; l < 2; l++) {
                    if (k == 0 && l == 0) continue;
                    int nx = x + k;
                    int ny = y + l;
                    if (nx >= 0 && nx < grid_size && ny >= 0 && ny < grid_size) {
                        grid[nx][ny] = 1;
                    }
                }
            }
        }
    }

    // Count the number of clusters
    int clusters = 0;
    for (int i = 0; i < grid_size; i++) {
        for (int j = 0; j < grid_size; j++) {
            if (grid[i][j] == 1) {
                clusters++;
            }
        }
    }

    // Print the number of clusters
    printf("Number of clusters: %d\n", clusters);

    return 0;
}