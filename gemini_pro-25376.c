//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Dimensions of the grid
#define GRID_WIDTH 20
#define GRID_HEIGHT 20

// Probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Boolean type definition
typedef int bool;
#define true 1
#define false 0

// Cell type definition
typedef struct cell {
    bool is_open;
    bool is_visited;
} cell_t;

// Grid type definition
typedef struct grid {
    cell_t cells[GRID_WIDTH][GRID_HEIGHT];
} grid_t;

// Function to initialize the grid
void init_grid(grid_t *grid) {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            grid->cells[i][j].is_open = (rand() / (double)RAND_MAX) < OPEN_PROBABILITY;
            grid->cells[i][j].is_visited = false;
        }
    }
}

// Function to print the grid
void print_grid(grid_t *grid) {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            printf("%c", grid->cells[i][j].is_open ? ' ' : '#');
        }
        printf("\n");
    }
}

// Function to check if a cell is open
bool is_open(grid_t *grid, int i, int j) {
    return grid->cells[i][j].is_open;
}

// Function to check if a cell has been visited
bool is_visited(grid_t *grid, int i, int j) {
    return grid->cells[i][j].is_visited;
}

// Function to mark a cell as visited
void visit_cell(grid_t *grid, int i, int j) {
    grid->cells[i][j].is_visited = true;
}

// Function to check if a cell is part of a percolating cluster
bool is_percolating(grid_t *grid, int i, int j) {
    // Check if the cell is open and has been visited
    if (!is_open(grid, i, j) || is_visited(grid, i, j)) {
        return false;
    }

    // Mark the cell as visited
    visit_cell(grid, i, j);

    // Check if the cell is on the top or bottom row
    bool is_on_top_row = i == 0;
    bool is_on_bottom_row = i == GRID_HEIGHT - 1;

    // Check if the cell is connected to a percolating cluster
    bool is_connected_to_top = is_on_top_row || is_percolating(grid, i - 1, j);
    bool is_connected_to_bottom = is_on_bottom_row || is_percolating(grid, i + 1, j);

    // Return true if the cell is connected to a percolating cluster
    return is_connected_to_top || is_connected_to_bottom;
}

// Function to find the largest percolating cluster
int find_largest_cluster(grid_t *grid) {
    int largest_cluster = 0;

    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            // Check if the cell is part of a percolating cluster
            if (is_percolating(grid, i, j)) {
                // Count the number of cells in the cluster
                int cluster_size = 1;
                for (int k = i - 1; k <= i + 1; k++) {
                    for (int l = j - 1; l <= j + 1; l++) {
                        if (k >= 0 && k < GRID_WIDTH && l >= 0 && l < GRID_HEIGHT && is_percolating(grid, k, l)) {
                            cluster_size++;
                        }
                    }
                }

                // Update the largest cluster size
                if (cluster_size > largest_cluster) {
                    largest_cluster = cluster_size;
                }
            }
        }
    }

    return largest_cluster;
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a grid
    grid_t grid;

    // Initialize the grid
    init_grid(&grid);

    // Print the grid
    printf("Initial grid:\n");
    print_grid(&grid);

    // Find the largest percolating cluster
    int largest_cluster = find_largest_cluster(&grid);

    // Print the size of the largest percolating cluster
    printf("Size of the largest percolating cluster: %d\n", largest_cluster);

    return 0;
}