//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

// Function prototypes
void initialize_grid(int grid[HEIGHT][WIDTH], int live_cells);
void print_grid(int grid[HEIGHT][WIDTH]);
void update_grid(int grid[HEIGHT][WIDTH]);
int count_live_neighbors(int grid[HEIGHT][WIDTH], int x, int y);

int main() {
    int grid[HEIGHT][WIDTH] = {0};
    int live_cells = 100; // Setting an initial number of live cells

    initialize_grid(grid, live_cells);
    printf("Initial Generation:\n");
    print_grid(grid);

    while (1) {
        printf("Next Generation:\n");
        update_grid(grid);
        print_grid(grid);
        usleep(500000); // Sleep for 500 milliseconds to slow down the output
    }

    return 0;
}

void initialize_grid(int grid[HEIGHT][WIDTH], int live_cells) {
    srand(time(NULL)); // Seed for randomness
    for (int i = 0; i < live_cells; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        grid[y][x] = 1; // Set a cell to be alive
    }
    // This function serves to bring randomness and simulate the emergence of life.
}

void print_grid(int grid[HEIGHT][WIDTH]) {
    system("clear"); // Clear the terminal screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x]) {
                printf("██"); // Alive cells
            } else {
                printf("  "); // Dead cells
            }
        }
        printf("\n");
    }
    // The grid represents a microcosm where each cell’s fate is dictated by its neighbors.
}

void update_grid(int grid[HEIGHT][WIDTH]) {
    int new_grid[HEIGHT][WIDTH] = {0}; // Temporary grid to hold new states
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int live_neighbors = count_live_neighbors(grid, x, y);
            if (grid[y][x] == 1) {
                new_grid[y][x] = (live_neighbors == 2 || live_neighbors == 3) ? 1 : 0;
            } else {
                new_grid[y][x] = (live_neighbors == 3) ? 1 : 0;
            }
            // Here, new life arises from the ashes of the old; a dance of survival.
        }
    }
    // Copy the new grid back to the original grid
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = new_grid[y][x];
        }
    }
}

int count_live_neighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                count += grid[ny][nx];
            }
            // Each neighbor is a potential influencer in this intricate web of life.
        }
    }
    return count; // Returning the total count of alive neighbors.
}