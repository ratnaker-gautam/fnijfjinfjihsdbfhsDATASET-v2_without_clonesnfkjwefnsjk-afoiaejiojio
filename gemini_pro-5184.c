//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: lively
#include <stdio.h>
#include <stdlib.h>

// Game of Life constants
#define GRID_SIZE 20
#define GENERATIONS 100

// Cell states
enum cell_state {
    DEAD = 0,
    ALIVE = 1
};

// Game grid
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the game grid with random cell states
void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// Print the game grid
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j] ? '*' : ' ');
        }
        printf("\n");
    }
}

// Count the number of live neighbors for a given cell
int count_live_neighbors(int x, int y) {
    int count = 0;

    // Check all 8 adjacent cells
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            // Skip the cell itself
            if (i == 0 && j == 0) {
                continue;
            }

            // Wrap around the grid if necessary
            int neighbor_x = (x + i + GRID_SIZE) % GRID_SIZE;
            int neighbor_y = (y + j + GRID_SIZE) % GRID_SIZE;

            // Count the live neighbor
            if (grid[neighbor_x][neighbor_y] == ALIVE) {
                count++;
            }
        }
    }

    return count;
}

// Update the game grid for the next generation
void update_grid() {
    // Create a temporary grid to store the updated cell states
    int new_grid[GRID_SIZE][GRID_SIZE];

    // Iterate over each cell in the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Get the number of live neighbors for the cell
            int live_neighbors = count_live_neighbors(i, j);

            // Apply the Game of Life rules to update the cell state
            if (grid[i][j] == ALIVE) {
                // An alive cell with 2 or 3 live neighbors survives
                if (live_neighbors == 2 || live_neighbors == 3) {
                    new_grid[i][j] = ALIVE;
                } else {
                    // An alive cell with fewer than 2 or more than 3 live neighbors dies
                    new_grid[i][j] = DEAD;
                }
            } else {
                // A dead cell with exactly 3 live neighbors is born
                if (live_neighbors == 3) {
                    new_grid[i][j] = ALIVE;
                } else {
                    // A dead cell with any other number of live neighbors remains dead
                    new_grid[i][j] = DEAD;
                }
            }
        }
    }

    // Copy the updated cell states to the original grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    // Initialize the game grid
    initialize_grid();

    // Print the initial grid
    printf("Initial grid:\n");
    print_grid();

    // Run the Game of Life for the specified number of generations
    for (int i = 0; i < GENERATIONS; i++) {
        // Update the game grid
        update_grid();

        // Print the updated grid
        printf("\nGeneration %d:\n", i + 1);
        print_grid();
    }

    return 0;
}