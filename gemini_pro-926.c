//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Dimensions of the grid
#define WIDTH 10
#define HEIGHT 10

// Probability of a cell being open
#define P_OPEN 0.5

// Array to store the grid
int grid[WIDTH][HEIGHT];

// Function to generate a random grid
void generate_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = (rand() < RAND_MAX * P_OPEN) ? 1 : 0;
        }
    }
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a cell is open
int is_open(int i, int j) {
    return grid[i][j] == 1;
}

// Function to check if a cell is on the top of the grid
int is_top(int i) {
    return i == 0;
}

// Function to check if a cell is on the bottom of the grid
int is_bottom(int i) {
    return i == WIDTH - 1;
}

// Function to check if a cell is on the left of the grid
int is_left(int j) {
    return j == 0;
}

// Function to check if a cell is on the right of the grid
int is_right(int j) {
    return j == HEIGHT - 1;
}

// Function to check if a cell is percolating
int is_percolating(int i, int j) {
    // If the cell is on the top of the grid, it is percolating
    if (is_top(i)) {
        return 1;
    }

    // If the cell is not on the top of the grid, check if it is open
    if (!is_open(i, j)) {
        return 0;
    }

    // If the cell is open, check if any of its neighbors is percolating
    return is_percolating(i - 1, j) || is_percolating(i + 1, j) || is_percolating(i, j - 1) || is_percolating(i, j + 1);
}

// Function to find the largest cluster of open cells
int find_largest_cluster() {
    int max_cluster_size = 0;

    // Iterate over all cells in the grid
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // If the cell is open, start a new cluster
            if (is_open(i, j)) {
                int cluster_size = 1;

                // Recursively explore the cluster
                cluster_size += find_cluster_size(i, j);

                // Update the maximum cluster size
                if (cluster_size > max_cluster_size) {
                    max_cluster_size = cluster_size;
                }
            }
        }
    }

    return max_cluster_size;
}

// Function to recursively explore a cluster of open cells
int find_cluster_size(int i, int j) {
    // If the cell is not open, return 0
    if (!is_open(i, j)) {
        return 0;
    }

    // Mark the cell as visited
    grid[i][j] = -1;

    // Recursively explore the cluster
    return 1 + find_cluster_size(i - 1, j) + find_cluster_size(i + 1, j) + find_cluster_size(i, j - 1) + find_cluster_size(i, j + 1);
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the grid
    generate_grid();

    // Print the grid
    print_grid();

    // Check if the grid is percolating
    if (is_percolating(WIDTH - 1, HEIGHT - 1)) {
        printf("The grid is percolating.\n");
    } else {
        printf("The grid is not percolating.\n");
    }

    // Find the largest cluster of open cells
    int max_cluster_size = find_largest_cluster();

    // Print the largest cluster size
    printf("The largest cluster of open cells has size %d.\n", max_cluster_size);

    return 0;
}