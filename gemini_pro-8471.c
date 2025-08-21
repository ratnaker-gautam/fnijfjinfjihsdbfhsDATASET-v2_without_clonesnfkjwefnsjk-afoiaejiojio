//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the size of the grid
#define GRID_SIZE 20

// Define the number of generations
#define GENERATIONS 10

// Define the types of cells
typedef enum {
    DEAD,
    ALIVE
} cell_t;

// Define the grid
cell_t grid[GRID_SIZE][GRID_SIZE];

// Define the neighbor offsets
int neighbor_offsets[8][2] = {
    {-1, -1}, {-1,  0}, {-1,  1},
    { 0, -1},           { 0,  1},
    { 1, -1}, { 1,  0}, { 1,  1}
};

// Function to initialize the grid
void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// Function to count the number of living neighbors
int count_living_neighbors(int x, int y) {
    int count = 0;
    for (int i = 0; i < 8; i++) {
        int neighbor_x = x + neighbor_offsets[i][0];
        int neighbor_y = y + neighbor_offsets[i][1];
        if (neighbor_x >= 0 && neighbor_x < GRID_SIZE && neighbor_y >= 0 && neighbor_y < GRID_SIZE) {
            if (grid[neighbor_x][neighbor_y] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

// Function to update the grid
void update_grid() {
    cell_t new_grid[GRID_SIZE][GRID_SIZE];
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int living_neighbors = count_living_neighbors(i, j);
            if (grid[i][j] == ALIVE) {
                if (living_neighbors < 2 || living_neighbors > 3) {
                    new_grid[i][j] = DEAD;
                } else {
                    new_grid[i][j] = ALIVE;
                }
            } else {
                if (living_neighbors == 3) {
                    new_grid[i][j] = ALIVE;
                } else {
                    new_grid[i][j] = DEAD;
                }
            }
        }
    }
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c", grid[i][j] == ALIVE ? 'O' : ' ');
        }
        printf("\n");
    }
}

int main() {
    // Initialize the grid
    initialize_grid();

    // Print the initial grid
    printf("Initial grid:\n");
    print_grid();

    // Update the grid for a number of generations
    for (int i = 0; i < GENERATIONS; i++) {
        update_grid();
    }

    // Print the final grid
    printf("Final grid:\n");
    print_grid();

    return 0;
}