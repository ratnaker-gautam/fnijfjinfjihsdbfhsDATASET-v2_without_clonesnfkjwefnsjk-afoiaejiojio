//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CELLS 100
#define MAX_GENERATIONS 10

// Structure to represent a cell
typedef struct cell {
    int alive;   // Whether the cell is alive or not
    int neighbors[8]; // Number of alive neighbors in each direction
} cell;

// Function to initialize the grid with random alive cells
void init_grid(cell grid[MAX_CELLS][MAX_GENERATIONS]) {
    int i, j;
    for (i = 0; i < MAX_CELLS; i++) {
        for (j = 0; j < MAX_GENERATIONS; j++) {
            grid[i][j].alive = (rand() % 2) == 0;
            grid[i][j].neighbors[0] = (rand() % 2) == 0;
            grid[i][j].neighbors[1] = (rand() % 2) == 0;
            grid[i][j].neighbors[2] = (rand() % 2) == 0;
            grid[i][j].neighbors[3] = (rand() % 2) == 0;
            grid[i][j].neighbors[4] = (rand() % 2) == 0;
            grid[i][j].neighbors[5] = (rand() % 2) == 0;
            grid[i][j].neighbors[6] = (rand() % 2) == 0;
            grid[i][j].neighbors[7] = (rand() % 2) == 0;
        }
    }
}

// Function to apply the game of life rules
void apply_rules(cell grid[MAX_CELLS][MAX_GENERATIONS]) {
    int i, j;
    for (i = 0; i < MAX_CELLS; i++) {
        for (j = 0; j < MAX_GENERATIONS; j++) {
            // Count the number of alive neighbors
            int alive_neighbors = 0;
            for (int k = 0; k < 8; k++) {
                if (grid[i][j].neighbors[k]) {
                    alive_neighbors++;
                }
            }
            
            // Apply the rules
            if (grid[i][j].alive && alive_neighbors < 2) {
                // Cell is alive and has fewer than 2 alive neighbors, so it dies
                grid[i][j].alive = 0;
            } else if (!grid[i][j].alive && alive_neighbors >= 2) {
                // Cell is dead and has more than 2 alive neighbors, so it comes to life
                grid[i][j].alive = 1;
            }
        }
    }
}

// Main function
int main() {
    cell grid[MAX_CELLS][MAX_GENERATIONS];
    init_grid(grid);
    
    for (int generation = 0; generation < MAX_GENERATIONS; generation++) {
        apply_rules(grid);
        
        // Print the current state of the grid
        for (int i = 0; i < MAX_CELLS; i++) {
            for (int j = 0; j < MAX_GENERATIONS; j++) {
                if (grid[i][j].alive) {
                    printf("*");
                } else {
                    printf(".");
                }
            }
            printf("\n");
        }
    }
    
    return 0;
}