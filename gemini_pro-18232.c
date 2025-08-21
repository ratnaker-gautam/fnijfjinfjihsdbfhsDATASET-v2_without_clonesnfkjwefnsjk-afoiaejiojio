//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>

#define GRID_SIZE 100
#define ALIVE 'X'
#define DEAD '.'

// Create a 2D grid of characters.
char grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid with random values.
void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = (rand() % 2 == 0) ? ALIVE : DEAD;
        }
    }
}

// Print the grid to the console.
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

// Count the number of alive neighbors of a cell.
int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = x-1; i <= x+1; i++) {
        for (int j = y-1; j <= y+1; j++) {
            // Ignore the cell itself.
            if (i == x && j == y) {
                continue;
            }
            // Wrap around the edges of the grid.
            int i_wrapped = (i + GRID_SIZE) % GRID_SIZE;
            int j_wrapped = (j + GRID_SIZE) % GRID_SIZE;
            // Count the alive neighbors.
            if (grid[i_wrapped][j_wrapped] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

// Update the grid based on the Game of Life rules.
void update_grid() {
    // Create a temporary grid to store the new values.
    char new_grid[GRID_SIZE][GRID_SIZE];

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Count the number of alive neighbors.
            int neighbors = count_neighbors(i, j);

            // Apply the Game of Life rules.
            if (grid[i][j] == ALIVE) {
                // An alive cell with 2 or 3 alive neighbors survives.
                if (neighbors == 2 || neighbors == 3) {
                    new_grid[i][j] = ALIVE;
                } else {
                    // Otherwise, the cell dies.
                    new_grid[i][j] = DEAD;
                }
            } else {
                // A dead cell with exactly 3 alive neighbors is born.
                if (neighbors == 3) {
                    new_grid[i][j] = ALIVE;
                } else {
                    // Otherwise, the cell remains dead.
                    new_grid[i][j] = DEAD;
                }
            }
        }
    }

    // Copy the new grid to the old grid.
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

// Run the Game of Life for a specified number of generations.
void run_game(int generations) {
    for (int i = 0; i < generations; i++) {
        // Update the grid based on the Game of Life rules.
        update_grid();

        // Print the grid to the console.
        print_grid();
    }
}

int main() {
    // Initialize the random number generator.
    srand(time(NULL));

    // Initialize the grid with random values.
    init_grid();

    // Run the Game of Life for 100 generations.
    run_game(100);

    return 0;
}