//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define GRID_SIZE 20

typedef struct {
    bool alive;
    int neighbors;
} Cell;

void print_grid(Cell grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c", grid[i][j].alive ? 'O' : '.');
        }
        printf("\n");
    }
}

int count_neighbors(Cell grid[GRID_SIZE][GRID_SIZE], int row, int col) {
    int count = 0;

    for (int i = row - 1; i <= row + 1; i++) {
        for (int j = col - 1; j <= col + 1; j++) {
            if (i >= 0 && i < GRID_SIZE && j >= 0 && j < GRID_SIZE && (i != row || j != col) && grid[i][j].alive) {
                count++;
            }
        }
    }

    return count;
}

void update_grid(Cell grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int neighbors = count_neighbors(grid, i, j);
            grid[i][j].neighbors = neighbors;

            if (grid[i][j].alive) {
                // Alive cell
                if (neighbors < 2 || neighbors > 3) {
                    grid[i][j].alive = false;
                }
            } else {
                // Dead cell
                if (neighbors == 3) {
                    grid[i][j].alive = true;
                }
            }
        }
    }
}

int main() {
    Cell grid[GRID_SIZE][GRID_SIZE] = {0};

    // Initialize the grid with a random pattern
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].alive = rand() % 2;
        }
    }

    // Print the initial grid
    printf("Initial grid:\n");
    print_grid(grid);

    // Update the grid 10 times
    for (int i = 0; i < 10; i++) {
        // Update the grid
        update_grid(grid);

        // Print the updated grid
        printf("Grid after %d generations:\n", i + 1);
        print_grid(grid);
    }

    return 0;
}