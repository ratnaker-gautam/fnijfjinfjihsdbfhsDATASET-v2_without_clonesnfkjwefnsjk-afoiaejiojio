//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Structure to represent a cell in the game of life
typedef struct cell {
    int alive; // Whether the cell is alive or not
    int neighbors_alive; // Number of alive neighbors
} cell_t;

// Function to initialize the grid with random values
void init_grid(cell_t* grid) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i * WIDTH + j].alive = (rand() % 2) == 0;
            grid[i * WIDTH + j].neighbors_alive = 0;
        }
    }
}

// Function to update the grid based on the game of life rules
void update_grid(cell_t* grid) {
    int i, j, neighbor_count;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            neighbor_count = 0;
            if (i - 1 >= 0 && grid[i - 1 * WIDTH + j].alive) {
                neighbor_count++;
            }
            if (i + 1 < HEIGHT && grid[i + 1 * WIDTH + j].alive) {
                neighbor_count++;
            }
            if (j - 1 >= 0 && grid[i * WIDTH + j - 1].alive) {
                neighbor_count++;
            }
            if (j + 1 < WIDTH && grid[i * WIDTH + j + 1].alive) {
                neighbor_count++;
            }
            if (grid[i * WIDTH + j].alive && neighbor_count == 2 ||
                    !grid[i * WIDTH + j].alive && neighbor_count == 3) {
                grid[i * WIDTH + j].alive = !grid[i * WIDTH + j].alive;
            }
        }
    }
}

// Function to print the grid
void print_grid(cell_t* grid) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", grid[i * WIDTH + j].alive ? 'O' : '.');
        }
        printf("\n");
    }
}

int main() {
    // Initialize the grid
    cell_t grid[HEIGHT][WIDTH];
    init_grid(grid);

    // Set the title of the game
    printf("Game of Life v1.0\n");

    // Main game loop
    while (1) {
        // Update the grid
        update_grid(grid);

        // Print the grid
        print_grid(grid);

        // Add a delay for the sake of nostalgia
        sleep(1);
    }

    return 0;
}