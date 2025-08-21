//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to simulate percolation
void percolation(int grid[100][100], int n, int m, int r) {
    // Mark all the cells as unvisited
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            grid[i][j] = 0;
        }
    }

    // Choose a random cell to start from
    int start_i = rand() % n;
    int start_j = rand() % m;
    grid[start_i][start_j] = 1;

    // Mark the adjacent cells as visited
    int i = start_i;
    int j = start_j;

    while (i >= 0 && j >= 0 && i < n && j < m) {
        if (grid[i][j] == 1) {
            grid[i - 1][j] = 1;
            grid[i][j + 1] = 1;
            grid[i + 1][j] = 1;
            grid[i][j - 1] = 1;
            grid[i][j] = 1;
            i--;
            j--;
        }
        else if (grid[i][j] == 0) {
            i++;
            j++;
        }
    }

    // Check if the grid is fully percolated
    int count = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }
    if (count == n * m) {
        printf("The grid is fully percolated.\n");
    }
    else {
        printf("The grid is not fully percolated.\n");
    }
}

int main() {
    // Define the grid size
    int n = 10;
    int m = 10;

    // Define the probability of percolation
    int r = 0.5;

    // Initialize the grid
    int grid[n][m];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            grid[i][j] = 0;
        }
    }

    // Run the percolation simulation
    percolation(grid, n, m, r);

    return 0;
}