//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD ' '

void initialize_grid(char grid[HEIGHT][WIDTH]);
void print_grid(char grid[HEIGHT][WIDTH]);
void update_grid(char grid[HEIGHT][WIDTH]);
int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y);
void toggle_cell(char grid[HEIGHT][WIDTH], int x, int y);
void pause_game(int seconds);

int main() {
    char grid[HEIGHT][WIDTH];

    // Initialize grid with random living cells
    initialize_grid(grid);

    // Game loop
    while (1) {
        print_grid(grid);
        update_grid(grid);
        pause_game(1);
    }

    return 0;
}

void initialize_grid(char grid[HEIGHT][WIDTH]) {
    srand(time(NULL));  // Seed for random number generation
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = (rand() % 5 == 0) ? ALIVE : DEAD;  // Randomly place living cells
        }
    }
}

void print_grid(char grid[HEIGHT][WIDTH]) {
    system("clear"); // Clear the terminal (Unix-based)
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
    printf("Use [CTRL+C] to exit or press Enter to toggle:\n");
}

void update_grid(char grid[HEIGHT][WIDTH]) {
    char new_grid[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int alive_neighbors = count_neighbors(grid, x, y);
            if (grid[y][x] == ALIVE) {
                new_grid[y][x] = (alive_neighbors < 2 || alive_neighbors > 3) ? DEAD : ALIVE;
            } else {
                new_grid[y][x] = (alive_neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = new_grid[y][x];
        }
    }
}

int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue;  // Skip the cell itself
            int new_x = x + dx;
            int new_y = y + dy;
            if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
                count += (grid[new_y][new_x] == ALIVE) ? 1 : 0;
            }
        }
    }
    return count;
}

void pause_game(int seconds) {
    for (int i = seconds; i > 0; i--) {
        printf("%d...\n", i);
        sleep(1);
    }
}