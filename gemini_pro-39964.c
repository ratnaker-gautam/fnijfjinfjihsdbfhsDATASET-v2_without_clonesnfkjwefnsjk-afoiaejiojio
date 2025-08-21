//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>

#define GRID_SIZE 20

// Represents a grid cell
typedef struct cell {
    int open; // Whether the cell is open or blocked
    int visited; // Whether the cell has been visited during the percolation process
} cell;

// Represents the grid
typedef struct grid {
    cell cells[GRID_SIZE][GRID_SIZE]; // The grid cells
    int num_open; // The number of open cells in the grid
} grid;

// Creates a new grid
grid* create_grid() {
    grid* g = malloc(sizeof(grid));
    assert(g != NULL);

    // Initialize the cells
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            g->cells[i][j].open = 0;
            g->cells[i][j].visited = 0;
        }
    }

    g->num_open = 0;

    return g;
}

// Frees the memory allocated for the grid
void destroy_grid(grid* g) {
    free(g);
}

// Opens a cell at the given coordinates
void open_cell(grid* g, int x, int y) {
    assert(x >= 0 && x < GRID_SIZE);
    assert(y >= 0 && y < GRID_SIZE);

    if (!g->cells[x][y].open) {
        g->cells[x][y].open = 1;
        g->num_open++;
    }
}

// Closes a cell at the given coordinates
void close_cell(grid* g, int x, int y) {
    assert(x >= 0 && x < GRID_SIZE);
    assert(y >= 0 && y < GRID_SIZE);

    if (g->cells[x][y].open) {
        g->cells[x][y].open = 0;
        g->num_open--;
    }
}

// Checks if a cell at the given coordinates is open
int is_cell_open(grid* g, int x, int y) {
    assert(x >= 0 && x < GRID_SIZE);
    assert(y >= 0 && y < GRID_SIZE);

    return g->cells[x][y].open;
}

// Checks if a cell at the given coordinates is visited
int is_cell_visited(grid* g, int x, int y) {
    assert(x >= 0 && x < GRID_SIZE);
    assert(y >= 0 && y < GRID_SIZE);

    return g->cells[x][y].visited;
}

// Marks a cell at the given coordinates as visited
void visit_cell(grid* g, int x, int y) {
    assert(x >= 0 && x < GRID_SIZE);
    assert(y >= 0 && y < GRID_SIZE);

    g->cells[x][y].visited = 1;
}

// Percolates the grid
int percolate(grid* g) {
    // Start from the top row and visit all open cells
    for (int i = 0; i < GRID_SIZE; i++) {
        if (g->cells[i][0].open) {
            visit_cell(g, i, 0);
            // Recursively visit all adjacent open cells
            percolate_recursively(g, i, 0);
        }
    }

    // Check if any cells in the bottom row have been visited
    for (int i = 0; i < GRID_SIZE; i++) {
        if (g->cells[i][GRID_SIZE - 1].visited) {
            return 1; // The grid percolates
        }
    }

    return 0; // The grid does not percolate
}

// Percolates the grid recursively
void percolate_recursively(grid* g, int x, int y) {
    // Visit the current cell
    visit_cell(g, x, y);

    // Recursively visit all adjacent open cells
    if (x > 0 && g->cells[x - 1][y].open && !g->cells[x - 1][y].visited) {
        percolate_recursively(g, x - 1, y);
    }
    if (x < GRID_SIZE - 1 && g->cells[x + 1][y].open && !g->cells[x + 1][y].visited) {
        percolate_recursively(g, x + 1, y);
    }
    if (y > 0 && g->cells[x][y - 1].open && !g->cells[x][y - 1].visited) {
        percolate_recursively(g, x, y - 1);
    }
    if (y < GRID_SIZE - 1 && g->cells[x][y + 1].open && !g->cells[x][y + 1].visited) {
        percolate_recursively(g, x, y + 1);
    }
}

// Prints the grid
void print_grid(grid* g) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", g->cells[i][j].open);
        }
        printf("\n");
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a grid
    grid* g = create_grid();

    // Open some cells randomly
    for (int i = 0; i < GRID_SIZE * GRID_SIZE / 2; i++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        open_cell(g, x, y);
    }

    // Print the grid
    print_grid(g);

    // Percolate the grid
    int percolates = percolate(g);

    // Print whether the grid percolates
    printf("The grid %s percolate.\n", percolates ? "does" : "does not");

    // Destroy the grid
    destroy_grid(g);

    return 0;
}