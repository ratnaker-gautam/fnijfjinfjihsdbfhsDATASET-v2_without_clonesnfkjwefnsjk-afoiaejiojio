//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 15
#define ALIVE 1
#define DEAD 0

void clear_screen() {
    // Clear terminal screen
    printf("\033[H\033[J");
}

void initialize_grid(int grid[HEIGHT][WIDTH]) {
    srand(time(NULL));
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = rand() % 2; // Randomly set cells to alive or dead
        }
    }
}

void print_grid(int grid[HEIGHT][WIDTH]) {
    clear_screen();
    printf("=== Cyberpunk Life Simulation ===\n");
    printf("==================================\n");
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x] == ALIVE) {
                printf(" \033[1;32m*\033[0m ");  // Green for alive cells
            } else {
                printf(" . ");  // Dot for dead cells
            }
        }
        printf("\n");
    }
    printf("\n==================================\n");
    printf("Press Ctrl+C to stop...\n");
}

int count_alive_neighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue; // Skip itself
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                count += grid[ny][nx];
            }
        }
    }
    return count;
}

void update_grid(int grid[HEIGHT][WIDTH]) {
    int new_grid[HEIGHT][WIDTH] = {0};

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int alive_neighbors = count_alive_neighbors(grid, x, y);
            if (grid[y][x] == ALIVE) {
                new_grid[y][x] = (alive_neighbors == 2 || alive_neighbors == 3) ? ALIVE : DEAD;
            } else {
                new_grid[y][x] = (alive_neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }

    memcpy(grid, new_grid, sizeof(new_grid));
}

int main() {
    int grid[HEIGHT][WIDTH];

    initialize_grid(grid);

    while (1) {
        print_grid(grid);
        update_grid(grid);
        usleep(200000); // Pause for 200 milliseconds
    }

    return 0;
}