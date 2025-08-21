//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Grid dimensions
#define ROWS 10
#define COLS 10

// Probability of a cell being open
#define P_OPEN 0.5

// Data structure to represent a grid of cells
typedef struct {
    bool open;  // True if the cell is open, false if it is closed
    int size;  // The size of the largest open cluster containing this cell
} Cell;

// Data structure to represent the state of the simulation
typedef struct {
    Cell grid[ROWS][COLS];  // The grid of cells
    int num_open;  // The number of open cells
    int max_cluster_size;  // The size of the largest open cluster
} State;

// Initialize the simulation state
void init_state(State *state) {
    state->num_open = 0;
    state->max_cluster_size = 0;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            state->grid[i][j].open = (rand() / (RAND_MAX + 1.0)) < P_OPEN;
            state->grid[i][j].size = 0;
        }
    }
}

// Print the simulation state
void print_state(const State *state) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", state->grid[i][j].open ? 'O' : '-');
        }
        printf("\n");
    }
}

// Run the simulation
void run_simulation(State *state) {
    // Initialize the cluster sizes
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            state->grid[i][j].size = 0;
        }
    }

    // Find the largest open cluster
    int max_cluster_size = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (state->grid[i][j].open) {
                int cluster_size = find_cluster_size(state, i, j);
                if (cluster_size > max_cluster_size) {
                    max_cluster_size = cluster_size;
                }
            }
        }
    }

    // Update the simulation state
    state->max_cluster_size = max_cluster_size;
}

// Find the size of the largest open cluster containing the given cell
int find_cluster_size(State *state, int row, int col) {
    // Check if the cell is open
    if (!state->grid[row][col].open) {
        return 0;
    }

    // Check if the cell has already been visited
    if (state->grid[row][col].size > 0) {
        return state->grid[row][col].size;
    }

    // Initialize the cluster size to 1
    int cluster_size = 1;

    // Recursively visit the neighboring cells
    if (row > 0) {
        cluster_size += find_cluster_size(state, row - 1, col);
    }
    if (row < ROWS - 1) {
        cluster_size += find_cluster_size(state, row + 1, col);
    }
    if (col > 0) {
        cluster_size += find_cluster_size(state, row, col - 1);
    }
    if (col < COLS - 1) {
        cluster_size += find_cluster_size(state, row, col + 1);
    }

    // Update the cluster size for the current cell
    state->grid[row][col].size = cluster_size;

    // Return the cluster size
    return cluster_size;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the simulation state
    State state;
    init_state(&state);

    // Run the simulation
    run_simulation(&state);

    // Print the simulation state
    print_state(&state);

    // Print the number of open cells and the size of the largest open cluster
    printf("Number of open cells: %d\n", state.num_open);
    printf("Size of largest open cluster: %d\n", state.max_cluster_size);

    return 0;
}