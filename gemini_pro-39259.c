//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 20

// Define the probability of a cell being occupied
#define OCCUPANCY_PROBABILITY 0.5

// Define the number of iterations to run the simulation
#define NUM_ITERATIONS 10000

// Define the data structure for a cell
typedef struct {
    int occupied;
    int visited;
} cell;

// Create a new grid
cell grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid
void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Set the cell to be unoccupied
            grid[i][j].occupied = 0;

            // Set the cell to be unvisited
            grid[i][j].visited = 0;
        }
    }
}

// Generate a random number between 0 and 1
double random_number() {
    return (double)rand() / (double)RAND_MAX;
}

// Occupy a cell
void occupy_cell(int i, int j) {
    grid[i][j].occupied = 1;
}

// Visit a cell
void visit_cell(int i, int j) {
    grid[i][j].visited = 1;
}

// Check if a cell is occupied
int is_occupied(int i, int j) {
    return grid[i][j].occupied;
}

// Check if a cell is visited
int is_visited(int i, int j) {
    return grid[i][j].visited;
}

// Check if a cell is on the edge of the grid
int is_on_edge(int i, int j) {
    return i == 0 || i == GRID_SIZE - 1 || j == 0 || j == GRID_SIZE - 1;
}

// Print the grid
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j].occupied);
        }
        printf("\n");
    }
}

// Run the percolation simulation
void run_simulation() {
    // Initialize the grid
    initialize_grid();

    // Generate a random number for each cell and occupy it if the number is less than the occupancy probability
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (random_number() < OCCUPANCY_PROBABILITY) {
                occupy_cell(i, j);
            }
        }
    }

    // Visit the cells on the top edge of the grid
    for (int j = 0; j < GRID_SIZE; j++) {
        if (!is_visited(0, j)) {
            visit_cell(0, j);
            check_neighbors(0, j);
        }
    }

    // Visit the cells on the bottom edge of the grid
    for (int j = 0; j < GRID_SIZE; j++) {
        if (!is_visited(GRID_SIZE - 1, j)) {
            visit_cell(GRID_SIZE - 1, j);
            check_neighbors(GRID_SIZE - 1, j);
        }
    }

    // Check if the top and bottom edges are connected
    int percolation_occurred = 0;
    for (int j = 0; j < GRID_SIZE; j++) {
        if (is_visited(0, j) && is_visited(GRID_SIZE - 1, j)) {
            percolation_occurred = 1;
            break;
        }
    }

    // Print the results of the simulation
    printf("Percolation occurred: %d\n", percolation_occurred);
}

// Check the neighbors of a cell
void check_neighbors(int i, int j) {
    // Check the cell above
    if (i > 0 && !is_visited(i - 1, j) && is_occupied(i - 1, j)) {
        visit_cell(i - 1, j);
        check_neighbors(i - 1, j);
    }

    // Check the cell below
    if (i < GRID_SIZE - 1 && !is_visited(i + 1, j) && is_occupied(i + 1, j)) {
        visit_cell(i + 1, j);
        check_neighbors(i + 1, j);
    }

    // Check the cell to the left
    if (j > 0 && !is_visited(i, j - 1) && is_occupied(i, j - 1)) {
        visit_cell(i, j - 1);
        check_neighbors(i, j - 1);
    }

    // Check the cell to the right
    if (j < GRID_SIZE - 1 && !is_visited(i, j + 1) && is_occupied(i, j + 1)) {
        visit_cell(i, j + 1);
        check_neighbors(i, j + 1);
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Run the simulation
    run_simulation();

    return 0;
}