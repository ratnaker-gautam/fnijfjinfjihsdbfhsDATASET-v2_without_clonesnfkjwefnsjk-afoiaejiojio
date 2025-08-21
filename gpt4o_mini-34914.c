//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD '.'

void initialize(char grid[HEIGHT][WIDTH]);
void printGrid(char grid[HEIGHT][WIDTH]);
void updateGrid(char grid[HEIGHT][WIDTH]);
int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y);

int main() {
    char grid[HEIGHT][WIDTH];
    initialize(grid);

    while (1) {
        printGrid(grid);
        updateGrid(grid);
        usleep(100000); // 100 ms delay
        printf("\e[H\e[J"); // Clear console (Linux compatible)
    }

    return 0;
}

void initialize(char grid[HEIGHT][WIDTH]) {
    srand(time(NULL));
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

void printGrid(char grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
}

void updateGrid(char grid[HEIGHT][WIDTH]) {
    char newGrid[HEIGHT][WIDTH];
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = countNeighbors(grid, x, y);

            if (grid[y][x] == ALIVE) {
                newGrid[y][x] = (neighbors == 2 || neighbors == 3) ? ALIVE : DEAD;
            } else {
                newGrid[y][x] = (neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = newGrid[y][x];
        }
    }
}

int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int newX = x + dx;
            int newY = y + dy;
            if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
                count += (grid[newY][newX] == ALIVE) ? 1 : 0;
            }
        }
    }
    return count;
}