//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50 // Define the size of the grid

// Function to generate a random number between 0 and 1
double rand_double() {
    return rand() / (double)RAND_MAX;
}

// Function to initialize the grid
void init_grid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand_double() > 0.5? 1 : 0; // Initialize with random values
        }
    }
}

// Function to print the grid
void print_grid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to calculate the next generation of the grid
void next_generation(int current_grid[SIZE][SIZE], int next_grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if ((k!= 0 || l!= 0) && current_grid[(i + k + SIZE) % SIZE][(j + l + SIZE) % SIZE] == 1) {
                        neighbors++;
                    }
                }
            }
            if (current_grid[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                next_grid[i][j] = 0;
            } else if (current_grid[i][j] == 0 && neighbors == 3) {
                next_grid[i][j] = 1;
            } else {
                next_grid[i][j] = current_grid[i][j];
            }
        }
    }
}

// Function to simulate the game of life
void game_of_life(int grid[SIZE][SIZE], int iterations) {
    int next_grid[SIZE][SIZE];
    init_grid(next_grid);

    for (int i = 0; i < iterations; i++) {
        next_generation(grid, next_grid);
        for (int j = 0; j < SIZE; j++) {
            for (int k = 0; k < SIZE; k++) {
                grid[j][k] = next_grid[j][k];
            }
        }
        print_grid(grid);
        sleep(1); // Add a delay to see the simulation
    }
}

int main() {
    srand(time(NULL)); // Initialize the random seed

    int grid[SIZE][SIZE];
    init_grid(grid);

    game_of_life(grid, 100); // Simulate the game of life for 100 iterations

    return 0;
}