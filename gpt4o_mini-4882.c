//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20
#define GENERATIONS 100

void initialize(char grid[HEIGHT][WIDTH]);
void printGrid(char grid[HEIGHT][WIDTH]);
void updateGrid(char grid[HEIGHT][WIDTH]);
int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y);

int main() {
    char grid[HEIGHT][WIDTH];
    srand(time(0)); // Seed the random number generator

    printf("Welcome to the Exciting Game of Life!\n");
    printf("The universe is initializing...\n");
    initialize(grid);

    for (int generation = 0; generation < GENERATIONS; generation++) {
        printf("Generation %d:\n", generation);
        printGrid(grid);
        updateGrid(grid);
        usleep(500000); // Sleep for half a second for better viewing
    }

    printf("The universe has completed its journey through %d generations!\n", GENERATIONS);
    return 0;
}

void initialize(char grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Randomly populate the grid with 'alive' and 'dead' cells
            grid[y][x] = (rand() % 2) ? '#' : ' ';
        }
    }
}

void printGrid(char grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", grid[y][x]);
        }
        printf("\n");
    }
    printf("\n");
}

void updateGrid(char grid[HEIGHT][WIDTH]) {
    char newGrid[HEIGHT][WIDTH];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = countNeighbors(grid, x, y);
            if (grid[y][x] == '#') { // Cell is alive
                if (neighbors < 2 || neighbors > 3) {
                    newGrid[y][x] = ' '; // Cell dies
                } else {
                    newGrid[y][x] = '#'; // Cell lives
                }
            } else { // Cell is dead
                if (neighbors == 3) {
                    newGrid[y][x] = '#'; // Cell comes to life
                } else {
                    newGrid[y][x] = ' '; // Cell stays dead
                }
            }
        }
    }

    // Update the grid to the new state
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = newGrid[y][x];
        }
    }
}

int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    // Check all adjacent cells
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dy == 0 && dx == 0) continue; // Skip the cell itself
            int newX = x + dx;
            int newY = y + dy;
            if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
                if (grid[newY][newX] == '#') {
                    count++;
                }
            }
        }
    }
    return count;
}