//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Grid dimensions
#define WIDTH 40
#define HEIGHT 40

// Probability of a cell being open
#define PROBABILITY 0.5

// Grid cells
typedef enum {
    OPEN,
    CLOSED
} cell_t;

// Grid
cell_t grid[WIDTH][HEIGHT];

// Initialize the grid
void init_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = rand() < PROBABILITY * RAND_MAX ? OPEN : CLOSED;
        }
    }
}

// Print the grid
void print_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", grid[i][j] == OPEN ? '#' : ' ');
        }
        printf("\n");
    }
}

// Check if a cell is open
int is_open(int x, int y) {
    return grid[x][y] == OPEN;
}

// Check if a cell is in bounds
int is_in_bounds(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

// Check if a cell is connected to the top of the grid
int is_connected_to_top(int x, int y) {
    if (!is_open(x, y)) {
        return 0;
    }
    if (y == 0) {
        return 1;
    }
    return is_connected_to_top(x, y - 1);
}

// Check if a cell is connected to the bottom of the grid
int is_connected_to_bottom(int x, int y) {
    if (!is_open(x, y)) {
        return 0;
    }
    if (y == HEIGHT - 1) {
        return 1;
    }
    return is_connected_to_bottom(x, y + 1);
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the grid
    init_grid();

    // Print the grid
    print_grid();

    // Check if the grid percolates
    int percolates = 0;
    for (int i = 0; i < WIDTH; i++) {
        if (is_connected_to_top(i, 0) && is_connected_to_bottom(i, HEIGHT - 1)) {
            percolates = 1;
            break;
        }
    }

    // Print the result
    printf("The grid %s percolate.\n", percolates ? "does" : "does not");

    return 0;
}