//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// Grid dimensions
#define WIDTH 80
#define HEIGHT 25

// Cell states
#define DEAD 0
#define ALIVE 1

// Initialize the grid with random cell states
int grid[HEIGHT][WIDTH];
void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// Count the number of alive neighbors of a cell
int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            // Skip the cell itself
            if (i == 0 && j == 0) {
                continue;
            }

            // Wrap around the edges of the grid
            int nx = (x + i + WIDTH) % WIDTH;
            int ny = (y + j + HEIGHT) % HEIGHT;

            // Count the alive neighbor
            if (grid[ny][nx] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

// Update the state of a cell based on the rules of Conway's Game of Life
void update_cell(int x, int y) {
    int neighbors = count_neighbors(x, y);

    // Apply the rules of the game
    if (grid[y][x] == ALIVE) {
        if (neighbors < 2 || neighbors > 3) {
            grid[y][x] = DEAD;
        }
    } else if (grid[y][x] == DEAD && neighbors == 3) {
        grid[y][x] = ALIVE;
    }
}

// Display the grid
void display_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j] == ALIVE ? '*' : ' ');
        }
        printf("\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the grid
    init_grid();

    // Run the simulation
    while (1) {
        // Update the grid
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                update_cell(j, i);
            }
        }

        // Display the grid
        display_grid();

        // Pause for a bit
        sleep(1);
    }

    return 0;
}