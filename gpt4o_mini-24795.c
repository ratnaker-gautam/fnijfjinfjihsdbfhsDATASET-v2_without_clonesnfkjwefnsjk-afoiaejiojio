//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

void initialize_grid(int grid[HEIGHT][WIDTH]) {
    // Sample initial configuration - Glider
    grid[1][2] = 1; 
    grid[2][3] = 1; 
    grid[3][1] = 1; 
    grid[3][2] = 1; 
    grid[3][3] = 1; 
}

void display_grid(int grid[HEIGHT][WIDTH]) {
    system("clear"); // Clear the console (Linux)
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1)
                printf("■ ");
            else
                printf("□ ");
        }
        printf("\n");
    }
}

int count_neighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int new_x = x + i;
            int new_y = y + j;

            // Wrap around grid edges
            if (new_x < 0) new_x = HEIGHT - 1;
            if (new_x >= HEIGHT) new_x = 0;
            if (new_y < 0) new_y = WIDTH - 1;
            if (new_y >= WIDTH) new_y = 0;

            count += grid[new_x][new_y];
        }
    }
    return count;
}

void update_grid(int current[HEIGHT][WIDTH], int next[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(current, i, j);

            if (current[i][j] == 1) {
                if (neighbors < 2 || neighbors > 3) {
                    next[i][j] = 0; // Cell dies
                } else {
                    next[i][j] = 1; // Cell lives
                }
            } else {
                if (neighbors == 3) {
                    next[i][j] = 1; // Cell becomes alive
                } else {
                    next[i][j] = 0; // Cell remains dead
                }
            }
        }
    }
}

int main() {
    int current[HEIGHT][WIDTH] = {0};
    int next[HEIGHT][WIDTH] = {0};

    initialize_grid(current);

    while (1) {
        display_grid(current);
        update_grid(current, next);

        // Swap the grids
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                current[i][j] = next[i][j];
            }
        }

        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}