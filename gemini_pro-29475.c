//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

// Grid dimensions
#define GRID_WIDTH 10
#define GRID_HEIGHT 10

// Probability of a site being open
#define P 0.5

// Data structure to represent a site
typedef struct site {
    int x;
    int y;
    int open;
} site;

// Data structure to represent the grid
typedef struct grid {
    site sites[GRID_WIDTH][GRID_HEIGHT];
} grid;

// Function to generate a random grid
void generate_grid(grid *g) {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            g->sites[i][j].x = i;
            g->sites[i][j].y = j;
            g->sites[i][j].open = (rand() < (P * RAND_MAX));
        }
    }
}

// Function to print the grid
void print_grid(grid *g) {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            printf("%c", g->sites[i][j].open ? 'O' : 'X');
        }
        printf("\n");
    }
}

// Function to check if a site is open
int is_open(grid *g, int x, int y) {
    if (x < 0 || x >= GRID_WIDTH || y < 0 || y >= GRID_HEIGHT) {
        return 0;
    }
    return g->sites[x][y].open;
}

// Function to check if a site is part of the percolating cluster
int is_percolating(grid *g, int x, int y) {
    if (!is_open(g, x, y)) {
        return 0;
    }

    // Check if the site is already part of the percolating cluster
    if (g->sites[x][y].open == 2) {
        return 1;
    }

    // Mark the site as part of the percolating cluster
    g->sites[x][y].open = 2;

    // Check if the site is connected to the top or bottom of the grid
    if (y == 0 || y == GRID_HEIGHT - 1) {
        return 1;
    }

    // Recursively check the neighboring sites
    return is_percolating(g, x - 1, y) || is_percolating(g, x + 1, y) || is_percolating(g, x, y - 1) || is_percolating(g, x, y + 1);
}

int main() {
    // Create a new grid
    grid g;

    // Generate a random grid
    generate_grid(&g);

    // Print the grid
    print_grid(&g);

    // Check if the grid percolates
    int percolates = is_percolating(&g, 0, 0);

    // Print the result
    printf("The grid %s percolate.\n", percolates ? "does" : "does not");

    return 0;
}