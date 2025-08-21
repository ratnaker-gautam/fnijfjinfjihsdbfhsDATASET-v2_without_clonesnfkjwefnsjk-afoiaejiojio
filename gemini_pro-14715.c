//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int grid[HEIGHT][WIDTH];
char displayGrid[HEIGHT][WIDTH];

void initGrid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = rand() % 2;
        }
    }
}

void display() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            displayGrid[y][x] = grid[y][x] ? 'X' : ' ';
        }
        displayGrid[y][WIDTH - 1] = '\0';
        printf("%s\n", displayGrid[y]);
    }
    printf("\n");
}

int countNeighbors(int y, int x) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dy == 0 && dx == 0) continue;
            int nx = (x + dx + WIDTH) % WIDTH;
            int ny = (y + dy + HEIGHT) % HEIGHT;
            count += grid[ny][nx];
        }
    }
    return count;
}

void update() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = countNeighbors(y, x);
            if (grid[y][x]) {
                if (neighbors < 2 || neighbors > 3) {
                    grid[y][x] = 0;
                }
            } else {
                if (neighbors == 3) {
                    grid[y][x] = 1;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initGrid();
    while (1) {
        display();
        update();
    }
    return 0;
}