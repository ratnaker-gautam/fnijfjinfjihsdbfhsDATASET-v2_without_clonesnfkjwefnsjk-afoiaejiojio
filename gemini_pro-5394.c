//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define WIDTH 20
#define HEIGHT 20

// Cell states
#define EMPTY 0
#define FILLED 1
#define BLOCKED 2

// Directions
#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3

// Initialize the grid
void init_grid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = EMPTY;
        }
    }
}

// Print the grid
void print_grid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            switch (grid[i][j]) {
                case EMPTY:
                    printf(" ");
                    break;
                case FILLED:
                    printf(".");
                    break;
                case BLOCKED:
                    printf("#");
                    break;
            }
        }
        printf("\n");
    }
}

// Check if a cell is valid
int is_valid(int grid[HEIGHT][WIDTH], int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[y][x] != BLOCKED;
}

// Fill a cell
void fill_cell(int grid[HEIGHT][WIDTH], int x, int y) {
    if (is_valid(grid, x, y) && grid[y][x] == EMPTY) {
        grid[y][x] = FILLED;
    }
}

// Percolate the grid
int percolate(int grid[HEIGHT][WIDTH]) {
    // Fill the top row
    for (int i = 0; i < WIDTH; i++) {
        fill_cell(grid, i, 0);
    }

    // Iterate through the grid
    for (int y = 1; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // If the cell is empty, percolate from above
            if (grid[y][x] == EMPTY) {
                int directions[] = {UP, LEFT, RIGHT};
                for (int i = 0; i < 3; i++) {
                    int dx = 0, dy = 0;
                    switch (directions[i]) {
                        case UP:
                            dy = -1;
                            break;
                        case LEFT:
                            dx = -1;
                            break;
                        case RIGHT:
                            dx = 1;
                            break;
                    }
                    if (is_valid(grid, x + dx, y + dy) && grid[y + dy][x + dx] == FILLED) {
                        fill_cell(grid, x, y);
                        break;
                    }
                }
            }
        }
    }

    // Check if the bottom row is filled
    for (int i = 0; i < WIDTH; i++) {
        if (grid[HEIGHT - 1][i] == FILLED) {
            return 1;
        }
    }

    return 0;
}

// Main function
int main() {
    // Set the random seed
    srand(time(NULL));

    // Initialize the grid
    int grid[HEIGHT][WIDTH];
    init_grid(grid);

    // Block some cells
    for (int i = 0; i < 100; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        grid[y][x] = BLOCKED;
    }

    // Print the grid
    printf("Initial grid:\n");
    print_grid(grid);

    // Percolate the grid
    printf("\nPercolating the grid...\n");
    int result = percolate(grid);

    // Print the result
    printf("\nResult:\n");
    print_grid(grid);
    if (result) {
        printf("The grid percolates!\n");
    } else {
        printf("The grid does not percolate.\n");
    }

    return 0;
}