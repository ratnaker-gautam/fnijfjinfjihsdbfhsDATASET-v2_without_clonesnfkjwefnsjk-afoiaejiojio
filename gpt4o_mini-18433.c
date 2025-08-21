//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 30
#define HEIGHT 20

#define ALIVE 'O'
#define DEAD ' '

void initialize_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = DEAD;
        }
    }

    // Randomly set some cells to ALIVE
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 5 == 0) { // 20% chance to be alive
                grid[i][j] = ALIVE;
            }
        }
    }
}

void display_grid(char grid[HEIGHT][WIDTH]) {
    system("clear"); // clear console before refreshing display
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
}

int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // skip the cell itself
            int nx = x + i;
            int ny = y + j;
            // Check if the neighbor is within bounds
            if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH) {
                if (grid[nx][ny] == ALIVE) {
                    count++;
                }
            }
        }
    }
    return count;
}

void update_grid(char grid[HEIGHT][WIDTH]) {
    char new_grid[HEIGHT][WIDTH];
    // Initialize new grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            new_grid[i][j] = grid[i][j];
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = count_neighbors(grid, i, j);
            if (grid[i][j] == ALIVE) {
                // Any live cell with two or three live neighbours survives
                if (alive_neighbors < 2 || alive_neighbors > 3) {
                    new_grid[i][j] = DEAD;
                }
            } else {
                // Any dead cell with exactly three live neighbours becomes a live cell
                if (alive_neighbors == 3) {
                    new_grid[i][j] = ALIVE;
                }
            }
        }
    }

    // Copy new grid back to old grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    char grid[HEIGHT][WIDTH];
    srand(time(NULL)); // Seed random number generator
    
    initialize_grid(grid);

    while (1) {
        display_grid(grid);
        update_grid(grid);
        usleep(200000); // Sleep for 0.2 seconds
    }

    return 0;
}