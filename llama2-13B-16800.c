//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KINGDOM_SIZE 10
#define LIFE_SPEED 2

// Structure to represent a cell in the game of life
typedef struct {
    int state; // 0 for dead, 1 for alive
    int neighbors; // Number of alive neighbors
} Cell;

// Function to initialize the game of life grid
void initGrid(Cell grid[KINGDOM_SIZE][KINGDOM_SIZE]) {
    int i, j;
    for (i = 0; i < KINGDOM_SIZE; i++) {
        for (j = 0; j < KINGDOM_SIZE; j++) {
            grid[i][j].state = (i + j) % 2; // Initialize cells as alive or dead randomly
            grid[i][j].neighbors = 0;
        }
    }
}

// Function to apply the game of life rules
void applyLifeRules(Cell grid[KINGDOM_SIZE][KINGDOM_SIZE]) {
    int i, j;
    for (i = 0; i < KINGDOM_SIZE; i++) {
        for (j = 0; j < KINGDOM_SIZE; j++) {
            // Count the number of alive neighbors
            int neighbors = 0;
            if (i - 1 >= 0 && grid[i - 1][j].state) neighbors++;
            if (i + 1 < KINGDOM_SIZE && grid[i + 1][j].state) neighbors++;
            if (j - 1 >= 0 && grid[i][j - 1].state) neighbors++;
            if (j + 1 < KINGDOM_SIZE && grid[i][j + 1].state) neighbors++;

            // Apply the game of life rules
            if (grid[i][j].state) {
                if (neighbors < 2 || neighbors > 3) {
                    grid[i][j].state = 0; // If not enough or too many alive neighbors, cell dies
                } else if (neighbors == 2 || neighbors == 3) {
                    grid[i][j].state = 1; // If exactly 2 or 3 alive neighbors, cell stays alive
                }
            } else {
                if (neighbors == 3) {
                    grid[i][j].state = 1; // If exactly 3 dead neighbors, cell comes to life
                }
            }
        }
    }
}

// Main function
int main() {
    Cell grid[KINGDOM_SIZE][KINGDOM_SIZE];
    initGrid(grid);

    for (int i = 0; i < 10; i++) {
        applyLifeRules(grid);
        printf("Generation %d\n", i);
        for (int j = 0; j < KINGDOM_SIZE; j++) {
            for (int k = 0; k < KINGDOM_SIZE; k++) {
                printf("%d ", grid[j][k].state);
            }
            printf("\n");
        }
        printf("\n");
    }

    return 0;
}