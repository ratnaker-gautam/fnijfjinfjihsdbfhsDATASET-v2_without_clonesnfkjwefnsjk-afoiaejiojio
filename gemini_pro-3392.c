//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>

// Grid dimensions
#define GRID_WIDTH 10
#define GRID_HEIGHT 10

// Probability of a cell being open
#define OPEN_PROBABILITY 0.5

// The grid of cells
bool grid[GRID_WIDTH][GRID_HEIGHT];

// The number of open cells
int num_open_cells;

// The size of the largest cluster
int max_cluster_size;

// Initializes the grid with random values
void initialize_grid() {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            // Generate a random number between 0 and 1
            double r = (double)rand() / RAND_MAX;

            // If the random number is less than the open probability, then the cell is open
            grid[i][j] = r < OPEN_PROBABILITY;
        }
    }
}

// Prints the grid to the console
void print_grid() {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            printf("%c", grid[i][j] ? '#' : '.'); // '?' is the ternary operator
        }
        printf("\n");
    }
}

// Counts the number of open cells in the grid
int count_open_cells() {
    int count = 0;
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            if (grid[i][j]) {
                count++;
            }
        }
    }
    return count;
}

// Finds the largest cluster of open cells in the grid
int find_max_cluster_size() {
    int max_size = 0;

    // Create a visited array to keep track of which cells have been visited
    bool visited[GRID_WIDTH][GRID_HEIGHT];
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            visited[i][j] = false;
        }
    }

    // Iterate over the grid and find all the clusters of open cells
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            if (grid[i][j] && !visited[i][j]) {
                int cluster_size = dfs(i, j, visited);
                if (cluster_size > max_size) {
                    max_size = cluster_size;
                }
            }
        }
    }

    return max_size;
}

// Performs a depth-first search to find the size of a cluster of open cells
int dfs(int x, int y, bool visited[GRID_WIDTH][GRID_HEIGHT]) {
    // Check if the cell is out of bounds or if it has already been visited
    if (x < 0 || x >= GRID_WIDTH || y < 0 || y >= GRID_HEIGHT || visited[x][y]) {
        return 0;
    }

    // Mark the cell as visited
    visited[x][y] = true;

    // Check if the cell is open
    if (!grid[x][y]) {
        return 0;
    }

    // Recursively call dfs on the neighboring cells
    int size = 1;
    size += dfs(x + 1, y, visited);
    size += dfs(x - 1, y, visited);
    size += dfs(x, y + 1, visited);
    size += dfs(x, y - 1, visited);

    return size;
}

int main() {
    // Initialize the grid
    initialize_grid();

    // Print the grid
    printf("Initial grid:\n");
    print_grid();

    // Count the number of open cells
    num_open_cells = count_open_cells();
    printf("Number of open cells: %d\n", num_open_cells);

    // Find the largest cluster of open cells
    max_cluster_size = find_max_cluster_size();
    printf("Size of the largest cluster: %d\n", max_cluster_size);

    return 0;
}