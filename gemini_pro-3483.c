//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 20
#define HEIGHT 20
#define GENERATIONS 100

typedef struct {
    int x;
    int y;
} Cell;

int main() {
    // Initialize the grid
    int grid[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = rand() % 2; // Randomly initialize each cell to 0 or 1
        }
    }

    // Initialize the queue of cells to be processed
    Cell queue[WIDTH * HEIGHT];
    int queueLength = 0;

    // Run the simulation for the specified number of generations
    for (int generation = 0; generation < GENERATIONS; generation++) {
        // Process all cells in the queue
        for (int i = 0; i < queueLength; i++) {
            Cell cell = queue[i];

            // Check the cell's neighbors
            int neighbors = 0;
            for (int x = cell.x - 1; x <= cell.x + 1; x++) {
                for (int y = cell.y - 1; y <= cell.y + 1; y++) {
                    // Check if the neighbor is within the grid and is alive
                    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[x][y]) {
                        neighbors++;
                    }
                }
            }

            // Update the cell's state based on the number of neighbors
            if (grid[cell.x][cell.y]) { // If the cell is alive
                if (neighbors < 2 || neighbors > 3) { // If the cell has less than 2 or more than 3 neighbors, it dies
                    grid[cell.x][cell.y] = 0;
                }
            } else { // If the cell is dead
                if (neighbors == 3) { // If the cell has exactly 3 neighbors, it comes to life
                    grid[cell.x][cell.y] = 1;
                    // Add the cell to the queue of cells to be processed
                    queue[queueLength++] = cell;
                }
            }
        }

        // Print the current generation of the grid
        printf("Generation %d:\n", generation);
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                printf("%c", grid[i][j] ? '#' : '.');
            }
            printf("\n");
        }
        printf("\n");

        // Clear the queue for the next generation
        queueLength = 0;
    }

    return 0;
}