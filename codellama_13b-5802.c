//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: high level of detail
/*
 * Game of Life
 *
 * This program simulates the game of life using a 2D grid of cells, where each cell
 * has a state (dead or alive) and can have up to 8 neighbors.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100
#define NEIGHBOR_COUNT 8

// Define the state of each cell
enum cell_state {
    DEAD = 0,
    ALIVE = 1
};

// Define the grid of cells
enum cell_state grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid with a random state
void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = (rand() % 2) == 0 ? DEAD : ALIVE;
        }
    }
}

// Calculate the next state of a cell based on its current state and the states of its neighbors
enum cell_state calculate_next_state(int x, int y) {
    int alive_neighbors = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int neighbor_x = (x + i + GRID_SIZE) % GRID_SIZE;
            int neighbor_y = (y + j + GRID_SIZE) % GRID_SIZE;
            if (grid[neighbor_x][neighbor_y] == ALIVE) {
                alive_neighbors++;
            }
        }
    }
    if (grid[x][y] == ALIVE) {
        return (alive_neighbors == 2 || alive_neighbors == 3) ? ALIVE : DEAD;
    } else {
        return (alive_neighbors == 3) ? ALIVE : DEAD;
    }
}

// Update the grid with the next state of each cell
void update_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = calculate_next_state(i, j);
        }
    }
}

// Print the current state of the grid
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    initialize_grid();
    print_grid();
    for (int i = 0; i < 100; i++) {
        update_grid();
        print_grid();
    }
    return 0;
}