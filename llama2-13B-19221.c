//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define WINDOW_WIDTH (CELL_SIZE * 10)
#define WINDOW_HEIGHT (CELL_SIZE * 20)

// Function to print the game of life grid
void print_grid(char grid[CELL_SIZE][CELL_SIZE]) {
    for (int i = 0; i < CELL_SIZE; i++) {
        for (int j = 0; j < CELL_SIZE; j++) {
            if (grid[i][j] == '1') {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to update the game of life grid
void update_grid(char grid[CELL_SIZE][CELL_SIZE], int generation) {
    for (int i = 0; i < CELL_SIZE; i++) {
        for (int j = 0; j < CELL_SIZE; j++) {
            int alive_neighbors = 0;
            int dead_neighbors = 0;

            // Count the number of alive and dead neighbors
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 || l == 0) {
                        continue;
                    }

                    if (grid[i + k][j + l] == '1') {
                        alive_neighbors++;
                    } else {
                        dead_neighbors++;
                    }
                }
            }

            // Update the cell based on the number of alive neighbors
            if (alive_neighbors < 2 && dead_neighbors == 0) {
                grid[i][j] = '0'; // If no alive neighbors, cell dies
            } else if (alive_neighbors > 3) {
                grid[i][j] = '0'; // If too many alive neighbors, cell dies
            } else {
                grid[i][j] = '1'; // If exactly 2 or 3 alive neighbors, cell lives
            }
        }
    }
}

int main() {
    char grid[CELL_SIZE][CELL_SIZE]; // Initialize the grid with random values
    srand(time(NULL));

    for (int i = 0; i < CELL_SIZE; i++) {
        for (int j = 0; j < CELL_SIZE; j++) {
            grid[i][j] = '0' + (rand() % 2); // Initialize cells with random values
        }
    }

    int generation = 0; // Initialize the generation counter

    while (1) {
        print_grid(grid);
        update_grid(grid, generation);
        generation++; // Increment the generation counter

        if (generation > 100) {
            break; // Stop the simulation after 100 generations
        }
    }

    return 0;
}