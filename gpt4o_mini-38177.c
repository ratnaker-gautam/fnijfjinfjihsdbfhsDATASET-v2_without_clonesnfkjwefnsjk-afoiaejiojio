//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define ALIVE 'O'
#define DEAD '.'

// Function prototypes
void initialize(char grid[HEIGHT][WIDTH]);
void print_grid(char grid[HEIGHT][WIDTH]);
void update_grid(char current[HEIGHT][WIDTH], char next[HEIGHT][WIDTH]);
int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y);

int main() {
    char grid[HEIGHT][WIDTH];
    char next[HEIGHT][WIDTH];

    // Initialize the grid
    initialize(grid);

    // Run the simulation
    while (1) {
        printf("\033[H\033[J"); // Clear the screen
        print_grid(grid);
        update_grid(grid, next);
        
        // Copy next to current grid for next iteration
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                grid[i][j] = next[i][j];
            }
        }
        
        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}

void initialize(char grid[HEIGHT][WIDTH]) {
    // Seed the random number generator
    srand(time(NULL));

    // Randomly populate the grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() % 2) ? ALIVE : DEAD;
        }
    }

    // Make sure to start with a known pattern, for example, a glider
    grid[1][2] = ALIVE; 
    grid[2][3] = ALIVE;
    grid[3][1] = ALIVE;
    grid[3][2] = ALIVE;
    grid[3][3] = ALIVE;
}

void print_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
    putchar('\n');
}

void update_grid(char current[HEIGHT][WIDTH], char next[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(current, i, j);
            if (current[i][j] == ALIVE) {
                next[i][j] = (neighbors == 2 || neighbors == 3) ? ALIVE : DEAD;
            } else {
                next[i][j] = (neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
}

int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH) {
                if (grid[nx][ny] == ALIVE) {
                    count++;
                }
            }
        }
    }
    return count;
}