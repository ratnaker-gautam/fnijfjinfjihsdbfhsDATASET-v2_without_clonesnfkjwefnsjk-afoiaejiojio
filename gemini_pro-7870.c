//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Grid dimensions
#define WIDTH 20
#define HEIGHT 20

// Probability of a cell being open
#define P 0.5

// Typedefs
typedef struct {
    bool open;
    int num_open_neighbors;
} cell_t;

typedef struct {
    cell_t grid[WIDTH][HEIGHT];
    int num_open_cells;
} grid_t;

// Function prototypes
void init_grid(grid_t *grid);
void print_grid(grid_t *grid);
bool is_open(grid_t *grid, int x, int y);
void open_cell(grid_t *grid, int x, int y);
int count_open_neighbors(grid_t *grid, int x, int y);
bool percolates(grid_t *grid);

// Main function
int main() {
    // Initialize the grid
    grid_t grid;
    init_grid(&grid);

    // Print the grid
    print_grid(&grid);

    // Open cells until the grid percolates
    while (!percolates(&grid)) {
        // Randomly choose a cell to open
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        // Open the cell
        open_cell(&grid, x, y);

        // Print the grid
        print_grid(&grid);
    }

    // The grid percolates!
    printf("The grid percolates!\n");

    return 0;
}

// Initializes the grid
void init_grid(grid_t *grid) {
    // Set all cells to closed
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid->grid[i][j].open = false;
            grid->grid[i][j].num_open_neighbors = 0;
        }
    }

    // Set the number of open cells to 0
    grid->num_open_cells = 0;
}

// Prints the grid
void print_grid(grid_t *grid) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf(grid->grid[i][j].open ? "O" : "X");
        }
        printf("\n");
    }
    printf("\n");
}

// Checks if a cell is open
bool is_open(grid_t *grid, int x, int y) {
    return grid->grid[x][y].open;
}

// Opens a cell
void open_cell(grid_t *grid, int x, int y) {
    // Check if the cell is already open
    if (is_open(grid, x, y)) {
        return;
    }

    // Open the cell
    grid->grid[x][y].open = true;

    // Increment the number of open cells
    grid->num_open_cells++;

    // Get the number of open neighbors.
    int num_open_neighbors = count_open_neighbors(grid, x, y);
    grid->grid[x][y].num_open_neighbors = num_open_neighbors;
}

// Counts the number of open neighbors
int count_open_neighbors(grid_t *grid, int x, int y) {
    int count = 0;

    // Check the cells around the given cell
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            // Skip the given cell
            if (i == 0 && j == 0) {
                continue;
            }

            // Check if the cell is open
            int nx = x + i;
            int ny = y + j;

            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                if (is_open(grid, nx, ny)) {
                    count++;
                }
            }
        }
    }

    return count;
}

// Checks if the grid percolates
bool percolates(grid_t *grid) {
    // Check if there is at least one open cell in the top row
    for (int i = 0; i < WIDTH; i++) {
        if (is_open(grid, i, 0)) {
            return true;
        }
    }

    // Check if there is at least one open cell in the bottom row
    for (int i = 0; i < WIDTH; i++) {
        if (is_open(grid, i, HEIGHT - 1)) {
            return true;
        }
    }

    // The grid does not percolate
    return false;
}