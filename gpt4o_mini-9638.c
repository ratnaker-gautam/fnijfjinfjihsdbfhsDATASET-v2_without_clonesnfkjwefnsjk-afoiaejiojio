//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

void initialize_grid(char grid[HEIGHT][WIDTH]);
void display_grid(char grid[HEIGHT][WIDTH]);
void update_grid(char grid[HEIGHT][WIDTH]);
int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y);

int main() {
    char grid[HEIGHT][WIDTH];
    initialize_grid(grid);

    while (1) {
        display_grid(grid);
        update_grid(grid);
        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}

void initialize_grid(char grid[HEIGHT][WIDTH]) {
    srand(time(NULL));
    
    // Fill grid with random living ('#') and dead ('.') cells
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = (rand() % 2) ? '#' : '.';
        }
    }
}

void display_grid(char grid[HEIGHT][WIDTH]) {
    system("clear"); // Clear the terminal 

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c ", grid[y][x]);
        }
        printf("\n");
    }
}

void update_grid(char grid[HEIGHT][WIDTH]) {
    char new_grid[HEIGHT][WIDTH];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = count_neighbors(grid, x, y);
            if (grid[y][x] == '#') {
                new_grid[y][x] = (neighbors < 2 || neighbors > 3) ? '.' : '#'; // Underpopulation or Overpopulation
            } else {
                new_grid[y][x] = (neighbors == 3) ? '#' : '.'; // Reproduction
            }
        }
    }

    // Copy the new grid back into the original grid
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = new_grid[y][x];
        }
    }
}

int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;

    // Check all eight possible directions
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dy == 0 && dx == 0) continue; // Skip the center cell
            int new_x = (x + dx + WIDTH) % WIDTH; // Wrap around horizontally
            int new_y = (y + dy + HEIGHT) % HEIGHT; // Wrap around vertically
            count += (grid[new_y][new_x] == '#') ? 1 : 0;
        }
    }

    return count;
}