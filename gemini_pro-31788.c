//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: future-proof
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WORLD_SIZE 100
#define NUM_GENERATIONS 1000

enum { DEAD, ALIVE };

typedef struct {
    int width;
    int height;
    int cells[WORLD_SIZE][WORLD_SIZE];
} World;

World world;

void init_world() {
    // Set all cells to dead
    memset(world.cells, DEAD, sizeof(world.cells));

    // Randomly set some cells to alive
    for (int i = 0; i < world.width; i++) {
        for (int j = 0; j < world.height; j++) {
            if (rand() % 2 == 0) {
                world.cells[i][j] = ALIVE;
            }
        }
    }
}

int count_neighbors(int x, int y) {
    int count = 0;

    // Check all 8 neighboring cells
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            // Skip the cell itself
            if (i == 0 && j == 0) {
                continue;
            }

            // Check if the neighboring cell is alive
            int neighbor_x = x + i;
            int neighbor_y = y + j;

            // Wrap around the edges of the world
            if (neighbor_x < 0) { neighbor_x = world.width - 1; }
            if (neighbor_x >= world.width) { neighbor_x = 0; }
            if (neighbor_y < 0) { neighbor_y = world.height - 1; }
            if (neighbor_y >= world.height) { neighbor_y = 0; }

            if (world.cells[neighbor_x][neighbor_y] == ALIVE) {
                count++;
            }
        }
    }

    return count;
}

void update_world() {
    // Create a new world to store the updated cells
    World new_world;
    new_world.width = world.width;
    new_world.height = world.height;

    // Iterate over each cell in the world
    for (int i = 0; i < world.width; i++) {
        for (int j = 0; j < world.height; j++) {

            // Get the number of neighbors for the current cell
            int num_neighbors = count_neighbors(i, j);

            // Apply the rules of the Game of Life
            if (world.cells[i][j] == ALIVE) {
                // If a living cell has less than 2 or more than 3 neighbors, it dies
                if (num_neighbors < 2 || num_neighbors > 3) {
                    new_world.cells[i][j] = DEAD;
                }
            } else {
                // If a dead cell has exactly 3 neighbors, it becomes alive
                if (num_neighbors == 3) {
                    new_world.cells[i][j] = ALIVE;
                }
            }
        }
    }

    // Copy the new world over the old world
    memcpy(world.cells, new_world.cells, sizeof(world.cells));
}

void print_world() {
    for (int i = 0; i < world.width; i++) {
        for (int j = 0; j < world.height; j++) {

            // Print an 'X' for alive cells, a space for dead cells
            printf("%c", world.cells[i][j] == ALIVE ? 'X' : ' ');
        }

        printf("\n");
    }
}

int main() {

    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the world
    world.width = WORLD_SIZE;
    world.height = WORLD_SIZE;
    init_world();

    // Run the game for a number of generations
    for (int i = 0; i < NUM_GENERATIONS; i++) {
        update_world();
        print_world();
        printf("\n");
    }

    return 0;
}