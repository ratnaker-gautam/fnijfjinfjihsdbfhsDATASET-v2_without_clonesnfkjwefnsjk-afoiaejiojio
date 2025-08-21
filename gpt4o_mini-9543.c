//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD '.'

// Function to initialize the grid with random values
void initialize_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

// Function to print the current state of the grid
void print_grid(char grid[HEIGHT][WIDTH]) {
    system("clear"); // clear the console for better visualization
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to count the number of alive neighbors for a given cell
int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int nx = x + i;
            int ny = y + j;

            // Count only alive neighbors within bounds
            if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH) {
                if (grid[nx][ny] == ALIVE) {
                    count++;
                }
            }
        }
    }
    
    return count;
}

// Function to update the grid according to the rules of the Game of Life
void update_grid(char grid[HEIGHT][WIDTH]) {
    char new_grid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = count_neighbors(grid, i, j);

            if (grid[i][j] == ALIVE) {
                // Cell is alive; it lives on to the next generation if it has 2 or 3 alive neighbors
                new_grid[i][j] = (alive_neighbors == 2 || alive_neighbors == 3) ? ALIVE : DEAD;
            } else {
                // Cell is dead; it becomes alive if it has exactly 3 alive neighbors
                new_grid[i][j] = (alive_neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }

    // Copy the new grid to the original grid
    memcpy(grid, new_grid, sizeof(new_grid));
}

int main() {
    char grid[HEIGHT][WIDTH];
    int generations;

    // Seed the random number generator
    srand(time(NULL));

    // Initialize the grid with random values
    initialize_grid(grid);

    // Ask the user for the number of generations
    printf("Welcome to the Game of Life!\n");
    printf("Enter the number of generations to simulate: ");
    scanf("%d", &generations);

    // Run the game for the specified number of generations
    for (int gen = 0; gen < generations; gen++) {
        print_grid(grid);
        update_grid(grid);
        usleep(200000); // Sleep for a short duration to visualize the changes
    }

    printf("Simulation complete!\n");
    return 0;
}