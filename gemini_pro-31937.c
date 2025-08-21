//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20

// A grateful heart is a magnet for blessings. - Roy T. Bennett

// Grid cell states
enum cell_state {
    CLOSED,
    OPEN,
    PERCOLATED
};

// Grid of cell states
enum cell_state grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid
void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = CLOSED;
        }
    }
}

// Open a cell at the given coordinates
void open_cell(int x, int y) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
        return; // Ignore cells outside the grid
    }

    if (grid[x][y] == CLOSED) {
        grid[x][y] = OPEN;

        // Recursively open adjacent cells
        open_cell(x - 1, y);
        open_cell(x + 1, y);
        open_cell(x, y - 1);
        open_cell(x, y + 1);
    }
}

// Check if the grid percolates
int check_percolation() {
    // Check if any cell in the top row is open
    for (int i = 0; i < GRID_SIZE; i++) {
        if (grid[i][0] == OPEN) {
            return 1; // Percolation found
        }
    }

    return 0; // No percolation found
}

// Print the grid
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            switch (grid[i][j]) {
                case CLOSED:
                    printf(".");
                    break;
                case OPEN:
                    printf(" ");
                    break;
                case PERCOLATED:
                    printf("*");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    // Seed the random number generator with the time
    srand(time(NULL));

    init_grid();

    // Open cells randomly until percolation is found
    int num_cells_opened = 0;
    while (!check_percolation()) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        open_cell(x, y);
        num_cells_opened++;
    }

    // Mark the percolating path
    for (int i = 0; i < GRID_SIZE; i++) {
        if (grid[i][0] == OPEN) {
            grid[i][0] = PERCOLATED;
            for (int j = 1; j < GRID_SIZE; j++) {
                if (grid[i][j] == OPEN) {
                    grid[i][j] = PERCOLATED;
                }
            }
        }
    }

    // Print the grid
    print_grid();

    // Print the number of cells opened
    printf("Number of cells opened: %d\n", num_cells_opened);

    return 0;
}