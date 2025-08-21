//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define GRID_WIDTH 10
#define GRID_HEIGHT 10

// Probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Cell states
#define CLOSED 0
#define OPEN 1
#define PERCOLATED 2

// Initialize the grid
void init_grid(int grid[GRID_WIDTH][GRID_HEIGHT]) {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            grid[i][j] = CLOSED;
        }
    }
}

// Open a cell
void open_cell(int grid[GRID_WIDTH][GRID_HEIGHT], int x, int y) {
    if (x < 0 || x >= GRID_WIDTH || y < 0 || y >= GRID_HEIGHT) {
        return;
    }

    if (grid[x][y] == CLOSED) {
        grid[x][y] = OPEN;

        // Check if the cell is now connected to the top of the grid
        if (y == 0) {
            grid[x][y] = PERCOLATED;
        }

        // Check if the cell is now connected to the bottom of the grid
        if (y == GRID_HEIGHT - 1) {
            grid[x][y] = PERCOLATED;
        }

        // Check if the cell is now connected to the left or right of the grid
        if (x > 0 && grid[x - 1][y] == PERCOLATED) {
            grid[x][y] = PERCOLATED;
        } else if (x < GRID_WIDTH - 1 && grid[x + 1][y] == PERCOLATED) {
            grid[x][y] = PERCOLATED;
        }
    }
}

// Print the grid
void print_grid(int grid[GRID_WIDTH][GRID_HEIGHT]) {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            switch (grid[i][j]) {
                case CLOSED:
                    printf(". ");
                    break;
                case OPEN:
                    printf("O ");
                    break;
                case PERCOLATED:
                    printf("* ");
                    break;
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the grid
    int grid[GRID_WIDTH][GRID_HEIGHT];
    init_grid(grid);

    // Open cells randomly
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            if ((double)rand() / RAND_MAX < OPEN_PROBABILITY) {
                open_cell(grid, i, j);
            }
        }
    }

    // Print the grid
    print_grid(grid);

    // Check if the grid percolates
    int percolates = 0;
    for (int i = 0; i < GRID_WIDTH; i++) {
        if (grid[i][GRID_HEIGHT - 1] == PERCOLATED) {
            percolates = 1;
        }
    }

    // Print whether the grid percolates or not
    if (percolates) {
        printf("The grid percolates!\n");
    } else {
        printf("The grid does not percolate.\n");
    }

    return 0;
}