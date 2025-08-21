//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define WIDTH 100
#define HEIGHT 100

// Game of Life rules
#define BIRTH_MIN 3
#define BIRTH_MAX 3
#define SURVIVE_MIN 2
#define SURVIVE_MAX 3

// Cell states
#define ALIVE 1
#define DEAD 0

// Grid
int grid[WIDTH][HEIGHT];

// Initialize the grid
void init_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// Count the number of alive neighbors of a cell
int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int nx = (x + i + WIDTH) % WIDTH;
            int ny = (y + j + HEIGHT) % HEIGHT;
            count += grid[nx][ny];
        }
    }
    return count;
}

// Update the grid based on the Game of Life rules
void update_grid() {
    int new_grid[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int neighbors = count_neighbors(i, j);
            if (grid[i][j] == ALIVE) {
                new_grid[i][j] = (neighbors >= SURVIVE_MIN && neighbors <= SURVIVE_MAX) ? ALIVE : DEAD;
            } else {
                new_grid[i][j] = (neighbors >= BIRTH_MIN && neighbors <= BIRTH_MAX) ? ALIVE : DEAD;
            }
        }
    }
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

// Print the grid
void print_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", grid[i][j] ? '█' : ' ');
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));
    
    // Initialize the grid
    init_grid();
    
    // Game loop
    while (1) {
    for (int i = 0; i < 100; i++){
        // Update the grid
        update_grid();
        
        // Print the grid
        print_grid();
        printf("\n");
    }
        // Sleep for 100 milliseconds
        sleep(100);
    }
    
    return 0;
}