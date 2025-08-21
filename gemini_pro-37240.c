//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Grid dimensions
#define ROWS 10
#define COLS 10

// Probability of a cell being open
#define P_OPEN 0.5

// Simulation parameters
#define NUM_SIMULATIONS 1000
#define MIN_CLUSTER_SIZE 5

// Cell states
typedef enum {
    CLOSED,
    OPEN
} cell_state_t;

// Grid of cells
cell_state_t grid[ROWS][COLS];

// Function to open a cell
void open_cell(int row, int col) {
    grid[row][col] = OPEN;
}

// Function to close a cell
void close_cell(int row, int col) {
    grid[row][col] = CLOSED;
}

// Function to check if a cell is open
bool is_open(int row, int col) {
    return grid[row][col] == OPEN;
}

// Function to check if a cell is closed
bool is_closed(int row, int col) {
    return grid[row][col] == CLOSED;
}

// Function to count the number of open cells in a cluster
int count_open_cells_in_cluster(int row, int col) {
    // Check if the cell is open
    if (!is_open(row, col)) {
        return 0;
    }

    // Initialize the cluster size to 1
    int cluster_size = 1;

    // Recursively check the cells adjacent to the current cell
    if (row > 0 && is_open(row - 1, col)) {
        cluster_size += count_open_cells_in_cluster(row - 1, col);
    }
    if (row < ROWS - 1 && is_open(row + 1, col)) {
        cluster_size += count_open_cells_in_cluster(row + 1, col);
    }
    if (col > 0 && is_open(row, col - 1)) {
        cluster_size += count_open_cells_in_cluster(row, col - 1);
    }
    if (col < COLS - 1 && is_open(row, col + 1)) {
        cluster_size += count_open_cells_in_cluster(row, col + 1);
    }

    // Return the cluster size
    return cluster_size;
}

// Function to perform a single simulation
void perform_simulation() {
    // Initialize the grid
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = (rand() < (RAND_MAX * P_OPEN)) ? OPEN : CLOSED;
        }
    }

    // Count the number of open cells
    int num_open_cells = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (is_open(i, j)) {
                num_open_cells++;
            }
        }
    }

    // Count the number of clusters
    int num_clusters = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (is_open(i, j)) {
                int cluster_size = count_open_cells_in_cluster(i, j);
                if (cluster_size >= MIN_CLUSTER_SIZE) {
                    num_clusters++;
                }
            }
        }
    }

    // Print the simulation results
    printf("Number of open cells: %d\n", num_open_cells);
    printf("Number of clusters: %d\n", num_clusters);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Perform the simulations
    for (int i = 0; i < NUM_SIMULATIONS; i++) {
        perform_simulation();
    }

    return 0;
}