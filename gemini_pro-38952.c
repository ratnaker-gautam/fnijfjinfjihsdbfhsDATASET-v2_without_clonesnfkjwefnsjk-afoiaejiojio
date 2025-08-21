//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: statistical
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 100

int main() {
    int grid[SIZE][SIZE];
    bool visited[SIZE][SIZE];
    int num_open_sites = 0;
    int num_clusters = 0;
    int max_cluster_size = 0;

    // Initialize the grid
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2;
            visited[i][j] = false;
        }
    }

    // Count the number of open sites
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                num_open_sites++;
            }
        }
    }

    // Perform a depth-first search to identify clusters
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (!visited[i][j] && grid[i][j] == 1) {
                int cluster_size = dfs(grid, visited, i, j);
                num_clusters++;
                if (cluster_size > max_cluster_size) {
                    max_cluster_size = cluster_size;
                }
            }
        }
    }

    // Print the results
    printf("Number of open sites: %d\n", num_open_sites);
    printf("Number of clusters: %d\n", num_clusters);
    printf("Maximum cluster size: %d\n", max_cluster_size);

    return 0;
}

int dfs(int grid[SIZE][SIZE], bool visited[SIZE][SIZE], int i, int j) {
    if (i < 0 || i >= SIZE || j < 0 || j >= SIZE) {
        return 0;
    }
    if (visited[i][j]) {
        return 0;
    }
    if (grid[i][j] == 0) {
        return 0;
    }

    visited[i][j] = true;

    return 1 + dfs(grid, visited, i - 1, j) + dfs(grid, visited, i + 1, j) + dfs(grid, visited, i, j - 1) + dfs(grid, visited, i, j + 1);
}