//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define NUM_CELLS 100
#define NUM_STATES 5

// Cell states
enum cell_state {
    EMPTY,
    WATER,
    LAND,
    CLOUD,
    RAIN
};

// Cell structure
struct cell {
    enum cell_state state;
    int humidity;
    int temperature;
};

// Grid of cells
struct cell grid[NUM_CELLS][NUM_CELLS];

// Initialize the grid
void initialize_grid() {
    for (int i = 0; i < NUM_CELLS; i++) {
        for (int j = 0; j < NUM_CELLS; j++) {
            // Set the state of the cell to empty
            grid[i][j].state = EMPTY;

            // Set the humidity and temperature of the cell to random values
            grid[i][j].humidity = rand() % 100;
            grid[i][j].temperature = rand() % 100;
        }
    }
}

// Update the grid
void update_grid() {
    for (int i = 0; i < NUM_CELLS; i++) {
        for (int j = 0; j < NUM_CELLS; j++) {
            // Get the current state of the cell
            enum cell_state state = grid[i][j].state;

            // Update the state of the cell based on its current state and the states of its neighbors
            switch (state) {
                case EMPTY:
                    // If the cell is empty, it can become water, land, or cloud
                    if (rand() % 100 < 20) {
                        grid[i][j].state = WATER;
                    } else if (rand() % 100 < 40) {
                        grid[i][j].state = LAND;
                    } else {
                        grid[i][j].state = CLOUD;
                    }
                    break;
                case WATER:
                    // If the cell is water, it can become land or cloud
                    if (rand() % 100 < 20) {
                        grid[i][j].state = LAND;
                    } else {
                        grid[i][j].state = CLOUD;
                    }
                    break;
                case LAND:
                    // If the cell is land, it can become water or cloud
                    if (rand() % 100 < 20) {
                        grid[i][j].state = WATER;
                    } else {
                        grid[i][j].state = CLOUD;
                    }
                    break;
                case CLOUD:
                    // If the cell is cloud, it can become rain or empty
                    if (rand() % 100 < 20) {
                        grid[i][j].state = RAIN;
                    } else {
                        grid[i][j].state = EMPTY;
                    }
                    break;
                case RAIN:
                    // If the cell is rain, it can become water or empty
                    if (rand() % 100 < 20) {
                        grid[i][j].state = WATER;
                    } else {
                        grid[i][j].state = EMPTY;
                    }
                    break;
            }
        }
    }
}

// Print the grid
void print_grid() {
    for (int i = 0; i < NUM_CELLS; i++) {
        for (int j = 0; j < NUM_CELLS; j++) {
            // Get the current state of the cell
            enum cell_state state = grid[i][j].state;

            // Print the state of the cell
            switch (state) {
                case EMPTY:
                    printf("  ");
                    break;
                case WATER:
                    printf("~ ");
                    break;
                case LAND:
                    printf("# ");
                    break;
                case CLOUD:
                    printf("/ ");
                    break;
                case RAIN:
                    printf("| ");
                    break;
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the grid
    initialize_grid();

    // Update the grid 100 times
    for (int i = 0; i < 100; i++) {
        update_grid();
    }

    // Print the grid
    print_grid();

    return 0;
}