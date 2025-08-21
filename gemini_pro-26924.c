//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Game of Life parameters
#define WIDTH 100
#define HEIGHT 100
#define ITERATIONS 100

// Grid of cells
int grid[WIDTH][HEIGHT];

// Neighbour offsets
int offsets[8][2] = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};

// Function to calculate the number of neighbours for a cell
int get_neighbours(int x, int y) {
    int neighbours = 0;
    for (int i = 0; i < 8; i++) {
        int nx = x + offsets[i][0];
        int ny = y + offsets[i][1];
        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && grid[nx][ny]) {
            neighbours++;
        }
    }
    return neighbours;
}

// Function to update the state of a cell
void update_cell(int x, int y) {
    int neighbours = get_neighbours(x, y);
    if (grid[x][y]) {
        if (neighbours < 2 || neighbours > 3) {
            grid[x][y] = 0;
        }
    } else {
        if (neighbours == 3) {
            grid[x][y] = 1;
        }
    }
}

// Function to run the Game of Life for a given number of iterations
void run_game(int iterations) {
    for (int i = 0; i < iterations; i++) {
        // Create a temporary grid to store the updated state of the cells
        int temp[WIDTH][HEIGHT];
        // Update the state of each cell
        for (int x = 0; x < WIDTH; x++) {
            for (int y = 0; y < HEIGHT; y++) {
                update_cell(x, y);
                temp[x][y] = grid[x][y];
            }
        }
        // Copy the updated state of the cells to the original grid
        for (int x = 0; x < WIDTH; x++) {
            for (int y = 0; y < HEIGHT; y++) {
                grid[x][y] = temp[x][y];
            }
        }
    }
}

// Function to create a random initial state for the grid
void create_random_state() {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            grid[x][y] = rand() % 2;
        }
    }
}

// Function to print the grid to the console
void print_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%d ", grid[x][y]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the grid with a random initial state
    create_random_state();
    
    // Run the game for a given number of iterations
    run_game(ITERATIONS);

    // Print the final state of the grid
    print_grid();

    return 0;
}