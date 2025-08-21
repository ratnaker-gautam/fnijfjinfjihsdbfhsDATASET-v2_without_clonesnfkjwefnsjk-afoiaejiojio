//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20
#define ALIVE '#'
#define DEAD '.'
#define INITIAL_DENSITY 0.25

void initialize(char grid[HEIGHT][WIDTH]);
void print_grid(char grid[HEIGHT][WIDTH]);
void update_grid(char grid[HEIGHT][WIDTH]);
int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y);

int main() {
    char grid[HEIGHT][WIDTH];
    srand(time(NULL));

    initialize(grid);

    while (1) {
        print_grid(grid);
        update_grid(grid);
        usleep(200000); // Sleep for 200 ms
        printf("\033[H\033[J"); // Clear the terminal
    }

    return 0;
}

void initialize(char grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if ((float)rand() / RAND_MAX < INITIAL_DENSITY) {
                grid[y][x] = ALIVE; // Cell is alive
            } else {
                grid[y][x] = DEAD;  // Cell is dead
            }
        }
    }
}

void print_grid(char grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
    printf("\n");
}

void update_grid(char grid[HEIGHT][WIDTH]) {
    char new_grid[HEIGHT][WIDTH];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int alive_neighbors = count_neighbors(grid, x, y);
            if (grid[y][x] == ALIVE) {
                if (alive_neighbors < 2 || alive_neighbors > 3) {
                    new_grid[y][x] = DEAD; // Cell dies
                } else {
                    new_grid[y][x] = ALIVE; // Cell lives on
                }
            } else {
                if (alive_neighbors == 3) {
                    new_grid[y][x] = ALIVE; // Cell becomes alive
                } else {
                    new_grid[y][x] = DEAD;  // Cell stays dead
                }
            }
        }
    }

    memcpy(grid, new_grid, sizeof(new_grid)); // Copy new grid to grid
}

int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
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