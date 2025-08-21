//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 40
#define ALIVE '@'
#define DEAD ' '
#define HEART '♥'

// Function to initialize the grid
void initialize_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 4 == 0) // Randomly place living cells
                grid[i][j] = ALIVE;
            else
                grid[i][j] = DEAD;
        }
    }
}

// Function to display the grid
void display_grid(char grid[HEIGHT][WIDTH]) {
    system("clear");
    printf("\033[1;32m"); // Set text color to green
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == ALIVE) {
                printf("%c", ALIVE);
            } else {
                printf("%c", DEAD);
            }
        }
        printf("\n");
    }
    printf("\033[0m"); // Reset text color
}

// Function to count alive neighbors
int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i == 0 && j == 0) || (x + i < 0) || (y + j < 0) || (x + i >= HEIGHT) || (y + j >= WIDTH)) {
                continue;
            }
            if (grid[(x + i) % HEIGHT][(y + j) % WIDTH] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

// Function to update the grid based on the rules
void update_grid(char grid[HEIGHT][WIDTH]) {
    char new_grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(grid, i, j);
            if (grid[i][j] == ALIVE) {
                // Any live cell with 2 or 3 neighbors survives
                new_grid[i][j] = (neighbors == 2 || neighbors == 3) ? ALIVE : DEAD;
            } else {
                // Any dead cell with exactly 3 neighbors becomes a live cell
                new_grid[i][j] = (neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

// Main function
int main() {
    srand(time(NULL));

    char grid[HEIGHT][WIDTH];
    initialize_grid(grid);

    while (1) {
        display_grid(grid);
        update_grid(grid);
        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}