//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define GRID_WIDTH 20
#define GRID_HEIGHT 20

// Probability of a cell being open
#define P_OPEN 0.5

// Cell states
typedef enum {
    CLOSED,
    OPEN,
    BLOCKED
} CellState;

// Grid of cell states
CellState grid[GRID_WIDTH][GRID_HEIGHT];

// Initialize the grid
void init_grid() {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            grid[i][j] = (rand() < P_OPEN * RAND_MAX) ? OPEN : CLOSED;
        }
    }
}

// Print the grid
void print_grid() {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            switch (grid[i][j]) {
                case CLOSED:
                    printf("⬛");
                    break;
                case OPEN:
                    printf("⬜");
                    break;
                case BLOCKED:
                    printf("⬛");
                    break;
            }
        }
        printf("\n");
    }
}

// Check if a cell is open
int is_open(int x, int y) {
    return grid[x][y] == OPEN;
}

// Check if a cell is blocked
int is_blocked(int x, int y) {
    return grid[x][y] == BLOCKED;
}

// Check if a cell is at the boundary
int is_boundary(int x, int y) {
    return x == 0 || x == GRID_WIDTH - 1 || y == 0 || y == GRID_HEIGHT - 1;
}

// Check if a cell is connected to the top boundary
int is_connected_to_top(int x, int y) {
    if (y == 0) {
        return 1;
    } else {
        return is_open(x, y - 1);
    }
}

// Check if a cell is connected to the bottom boundary
int is_connected_to_bottom(int x, int y) {
    if (y == GRID_HEIGHT - 1) {
        return 1;
    } else {
        return is_open(x, y + 1);
    }
}

// Check if a cell is part of a percolating cluster
int is_percolating(int x, int y) {
    return is_connected_to_top(x, y) && is_connected_to_bottom(x, y);
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the grid
    init_grid();

    // Print the initial grid
    printf("Initial grid:\n");
    print_grid();

    // Simulate percolation
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            // If the cell is open and not already blocked, check if it is part of a percolating cluster
            if (is_open(i, j) && !is_blocked(i, j)) {
                if (is_percolating(i, j)) {
                    // If the cell is part of a percolating cluster, block it
                    grid[i][j] = BLOCKED;
                }
            }
        }
    }

    // Print the final grid
    printf("Final grid:\n");
    print_grid();

    return 0;
}