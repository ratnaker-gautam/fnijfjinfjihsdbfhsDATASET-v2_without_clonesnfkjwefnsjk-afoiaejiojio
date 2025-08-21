//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 24
#define ALIVE '#'
#define DEAD ' '

typedef struct {
    char cells[HEIGHT][WIDTH];
} Grid;

void initGrid(Grid* grid) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Randomly generate alive and dead cells for a cyberpunk cityscape
            grid->cells[y][x] = (rand() % 4 == 0) ? ALIVE : DEAD;
        }
    }
}

void displayGrid(Grid* grid) {
    printf("\033[H\033[J"); // Clear the screen
    printf("Cybernetic City - Life Simulation\n");
    printf("Press CTRL+C to exit\n\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid->cells[y][x]);
        }
        putchar('\n');
    }
}

int countNeighbors(Grid* grid, int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int nx = (x + dx + WIDTH) % WIDTH; // Wrap around horizontally
            int ny = (y + dy + HEIGHT) % HEIGHT; // Wrap around vertically
            if (grid->cells[ny][nx] == ALIVE) count++;
        }
    }
    return count;
}

void updateGrid(Grid* grid) {
    char newCells[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = countNeighbors(grid, x, y);
            if (grid->cells[y][x] == ALIVE) {
                newCells[y][x] = (neighbors == 2 || neighbors == 3) ? ALIVE : DEAD;
            } else {
                newCells[y][x] = (neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
    memcpy(grid->cells, newCells, sizeof(newCells));
}

void addNeonSigns(Grid* grid) {
    for (int id = 0; id < 10; id++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        grid->cells[y][x] = 'N'; // N for Neon sign
    }
}

int main() {
    srand(time(NULL));
    Grid grid;
    initGrid(&grid);
    addNeonSigns(&grid);

    while (1) {
        displayGrid(&grid);
        updateGrid(&grid);
        usleep(100000); // Sleep for 0.1 seconds
    }

    return 0;
}