//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>

int main() {
    // Define the number of nodes in the grid
    int grid_size = 20;

    // Initialize the grid with all nodes being closed
    int grid[grid_size][grid_size];
    for (int i = 0; i < grid_size; i++) {
        for (int j = 0; j < grid_size; j++) {
            grid[i][j] = 0;
        }
    }

    // Set the initial node to be open
    int node_x = rand() % grid_size;
    int node_y = rand() % grid_size;
    grid[node_x][node_y] = 1;

    // Perform percolation simulation
    for (int i = 0; i < 1000000; i++) {
        // Check neighboring nodes
        int neighbors[8];
        neighbors[0] = grid[node_x-1][node_y-1];
        neighbors[1] = grid[node_x-1][node_y];
        neighbors[2] = grid[node_x-1][node_y+1];
        neighbors[3] = grid[node_x][node_y-1];
        neighbors[4] = grid[node_x][node_y+1];
        neighbors[5] = grid[node_x+1][node_y-1];
        neighbors[6] = grid[node_x+1][node_y];
        neighbors[7] = grid[node_x+1][node_y+1];

        // If the node is open and all neighboring nodes are also open, it becomes open
        if (neighbors[0] && neighbors[1] && neighbors[2] && neighbors[3] && neighbors[4] && neighbors[5] && neighbors[6] && neighbors[7]) {
            grid[node_x][node_y] = 1;
        }

        // If the node is open and at least one neighboring node is closed, it becomes closed
        if (grid[node_x][node_y] &&!(neighbors[0] || neighbors[1] || neighbors[2] || neighbors[3] || neighbors[4] || neighbors[5] || neighbors[6] || neighbors[7])) {
            grid[node_x][node_y] = 0;
        }

        // Move to a random neighboring node
        node_x = (node_x + 1) % grid_size;
        node_y = (node_y + 1) % grid_size;
    }

    // Count the number of open nodes
    int open_count = 0;
    for (int i = 0; i < grid_size; i++) {
        for (int j = 0; j < grid_size; j++) {
            if (grid[i][j]) {
                open_count++;
            }
        }
    }

    // Print the number of open nodes
    printf("Number of open nodes: %d\n", open_count);

    return 0;
}