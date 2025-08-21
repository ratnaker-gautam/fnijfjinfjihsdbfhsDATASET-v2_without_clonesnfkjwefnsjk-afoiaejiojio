//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD '.'

// Function prototypes
void init_grid(char grid[HEIGHT][WIDTH]);
void draw_grid(char grid[HEIGHT][WIDTH]);
void update_grid(char grid[HEIGHT][WIDTH]);
int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y);
void sleep_for_a_while(int seconds);

// Main function to run the Game of Life
int main() {
    char grid[HEIGHT][WIDTH];
    init_grid(grid);

    while (1) {
        system("clear");  // Clear the console for refresh
        draw_grid(grid);
        update_grid(grid);
        sleep_for_a_while(1);  // Pause for a while
    }
    
    return 0;
}

// Initialize the grid with a random pattern
void init_grid(char grid[HEIGHT][WIDTH]) {
    srand(time(NULL));  // Seed the random number generator
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

// Draw the grid to the console
void draw_grid(char grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
}

// Update the grid according to the rules of the Game of Life
void update_grid(char grid[HEIGHT][WIDTH]) {
    char new_grid[HEIGHT][WIDTH];  // Temporary grid for updates

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = count_neighbors(grid, x, y);
            // Apply the Game of Life rules
            if (grid[y][x] == ALIVE) {
                new_grid[y][x] = (neighbors < 2 || neighbors > 3) ? DEAD : ALIVE;
            } else {
                new_grid[y][x] = (neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }

    // Copy the new grid to the original grid
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = new_grid[y][x];
        }
    }
}

// Count the number of alive neighbors around a cell
int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dy == 0 && dx == 0) continue;  // Skip the cell itself
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                if (grid[ny][nx] == ALIVE) {
                    count++;
                }
            }
        }
    }
    return count;
}

// Pause for a specified number of seconds
void sleep_for_a_while(int seconds) {
    sleep(seconds);
}