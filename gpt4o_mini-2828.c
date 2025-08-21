//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20
#define LIVE '#'   // Live cell representation
#define DEAD '.'   // Dead cell representation

void initialize_grid(char grid[HEIGHT][WIDTH]);
void print_grid(char grid[HEIGHT][WIDTH]);
void update_grid(char current[HEIGHT][WIDTH], char next[HEIGHT][WIDTH]);
int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y);
void clear_screen();

int main() {
    char grid[HEIGHT][WIDTH];
    char next_grid[HEIGHT][WIDTH];

    initialize_grid(grid);

    int generations = 100;
    for (int gen = 0; gen < generations; gen++) {
        clear_screen();
        print_grid(grid);
        update_grid(grid, next_grid);
        memcpy(grid, next_grid, sizeof(grid)); // Prepare for the next generation
        usleep(200000); // Sleep for 200 milliseconds
    }
    return 0;
}

void initialize_grid(char grid[HEIGHT][WIDTH]) {
    // Fill grid with dead cells
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = DEAD;
        }
    }

    // "Seed" the grid with a glider pattern
    grid[1][0] = LIVE;
    grid[2][1] = LIVE;
    grid[0][2] = LIVE;
    grid[1][2] = LIVE;
    grid[2][2] = LIVE;
}

void print_grid(char grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
}

void update_grid(char current[HEIGHT][WIDTH], char next[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int alive_neighbors = count_neighbors(current, x, y);
            if (current[y][x] == LIVE) {
                next[y][x] = (alive_neighbors == 2 || alive_neighbors == 3) ? LIVE : DEAD;
            } else {
                next[y][x] = (alive_neighbors == 3) ? LIVE : DEAD;
            }
        }
    }
}

int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int neighbors = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (!(dx == 0 && dy == 0)) { // Exclude self
                int new_x = x + dx;
                int new_y = y + dy;
                if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
                    neighbors += (grid[new_y][new_x] == LIVE);
                }
            }
        }
    }
    return neighbors;
}

void clear_screen() {
    // ANSI escape sequence to clear screen
    printf("\033[H\033[J");
}