//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Random number generator
#define RAND_MAX_SEED 4294967295

// Grid dimensions
#define WIDTH 80
#define HEIGHT 25

// Cell states
#define ALIVE 'X'
#define DEAD '.'

// Number of iterations
#define ITERATIONS 100

// Array to store the grid
char grid[HEIGHT][WIDTH];

// Function to initialize the grid
void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Generate a random cell state
            grid[i][j] = (rand() % 2 == 0) ? ALIVE : DEAD;
        }
    }
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to count the number of living neighbors for a given cell
int count_neighbors(int x, int y) {
    int count = 0;

    // Check all adjacent cells
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            // Skip the target cell
            if (i == x && j == y) {
                continue;
            }

            // Check if the adjacent cell is alive
            if (grid[i][j] == ALIVE) {
                count++;
            }
        }
    }

    return count;
}

// Function to update the grid based on the Game of Life rules
void update_grid() {
    // Create a temporary grid to store the updated cell states
    char temp_grid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Count the number of living neighbors
            int neighbors = count_neighbors(i, j);

            // Apply the Game of Life rules to update the cell state
            if (grid[i][j] == ALIVE && (neighbors == 2 || neighbors == 3)) {
                temp_grid[i][j] = ALIVE;
            } else if (grid[i][j] == DEAD && neighbors == 3) {
                temp_grid[i][j] = ALIVE;
            } else {
                temp_grid[i][j] = DEAD;
            }
        }
    }

    // Copy the updated cell states to the original grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = temp_grid[i][j];
        }
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the grid
    init_grid();

    // Print the initial grid
    printf("Initial grid:\n");
    print_grid();

    // Run the Game of Life iterations
    for (int i = 0; i < ITERATIONS; i++) {
        // Update the grid based on the Game of Life rules
        update_grid();

        // Print the updated grid
        printf("\nIteration %d:\n", i + 1);
        print_grid();
    }

    return 0;
}