//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_WIDTH  80
#define GRID_HEIGHT 25

#define ALIVE   '#'
#define DEAD    '.'

// Global variables
char grid[GRID_HEIGHT][GRID_WIDTH];
int generation;

// Function prototypes
void initialize_grid();
void print_grid();
void update_grid();
int count_neighbors(int x, int y);

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the grid
    initialize_grid();

    // Print the initial grid
    print_grid();

    // Loop until the user quits
    while (1) {
        // Update the grid
        update_grid();

        // Print the updated grid
        print_grid();

        // Increment the generation counter
        generation++;

        // Pause for a bit
        getchar();
    }

    return 0;
}

void initialize_grid() {
    // Initialize the grid to all dead cells
    for (int i = 0; i < GRID_HEIGHT; i++) {
        for (int j = 0; j < GRID_WIDTH; j++) {
            grid[i][j] = DEAD;
        }
    }

    // Randomly place some alive cells
    for (int i = 0; i < GRID_HEIGHT; i++) {
        for (int j = 0; j < GRID_WIDTH; j++) {
            if (rand() % 10 == 0) {
                grid[i][j] = ALIVE;
            }
        }
    }
}

void print_grid() {
    // Print the grid to the console
    for (int i = 0; i < GRID_HEIGHT; i++) {
        for (int j = 0; j < GRID_WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
    printf("\nGeneration: %d\n", generation);
}

void update_grid() {
    // Create a temporary grid to store the updated values
    char new_grid[GRID_HEIGHT][GRID_WIDTH];

    // Loop through each cell in the grid
    for (int i = 0; i < GRID_HEIGHT; i++) {
        for (int j = 0; j < GRID_WIDTH; j++) {
            // Count the number of alive neighbors
            int num_neighbors = count_neighbors(i, j);

            // Update the cell based on the number of alive neighbors
            if (grid[i][j] == ALIVE) {
                if (num_neighbors < 2 || num_neighbors > 3) {
                    new_grid[i][j] = DEAD;
                } else {
                    new_grid[i][j] = ALIVE;
                }
            } else {
                if (num_neighbors == 3) {
                    new_grid[i][j] = ALIVE;
                } else {
                    new_grid[i][j] = DEAD;
                }
            }
        }
    }

    // Copy the temporary grid to the original grid
    for (int i = 0; i < GRID_HEIGHT; i++) {
        for (int j = 0; j < GRID_WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int count_neighbors(int x, int y) {
    // Count the number of alive neighbors of the cell at (x, y)
    int num_neighbors = 0;

    // Loop through the 8 neighbors of the cell
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            // Ignore the cell itself
            if (i == x && j == y) {
                continue;
            }

            // Check if the neighbor is alive
            if (grid[i][j] == ALIVE) {
                num_neighbors++;
            }
        }
    }

    return num_neighbors;
}