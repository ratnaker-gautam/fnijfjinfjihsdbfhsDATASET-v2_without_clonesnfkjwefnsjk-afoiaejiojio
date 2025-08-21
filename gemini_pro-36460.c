//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define P 0.5

int grid[N][N];
int visited[N][N];

int main() {
    srand(time(NULL));

    // Initialize the grid
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = (rand() / (RAND_MAX + 1.0)) < P;
            visited[i][j] = 0;
        }
    }

    int count = 0;

    // Iterate over the grid
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            // If the current cell is open and not visited, then start a new dfs
            if (grid[i][j] && !visited[i][j]) {
                int size = dfs(i, j);
                count += size > 0;
            }
        }
    }

    // Print the number of clusters
    printf("Number of clusters: %d\n", count);

    return 0;
}

// Depth-first search
int dfs(int i, int j) {
    // Mark the current cell as visited
    visited[i][j] = 1;

    int size = 1;

    // Recursively visit all adjacent cells
    if (i > 0 && grid[i - 1][j] && !visited[i - 1][j])
        size += dfs(i - 1, j);
    if (i < N - 1 && grid[i + 1][j] && !visited[i + 1][j])
        size += dfs(i + 1, j);
    if (j > 0 && grid[i][j - 1] && !visited[i][j - 1])
        size += dfs(i, j - 1);
    if (j < N - 1 && grid[i][j + 1] && !visited[i][j + 1])
        size += dfs(i, j + 1);

    return size;
}