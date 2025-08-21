//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

int grid[HEIGHT][WIDTH];
int nextGrid[HEIGHT][WIDTH];

void printGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j] ? '#' : '.');
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            if (x + i >= 0 && x + i < HEIGHT && y + j >= 0 && y + j < WIDTH) {
                count += grid[x + i][y + j];
            }
        }
    }
    return count;
}

void updateGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(i, j);
            if (grid[i][j]) {
                if (neighbors < 2 || neighbors > 3) {
                    nextGrid[i][j] = 0;
                } else {
                    nextGrid[i][j] = 1;
                }
            } else {
                if (neighbors == 3) {
                    nextGrid[i][j] = 1;
                } else {
                    nextGrid[i][j] = 0;
                }
            }
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = nextGrid[i][j];
        }
    }
}

int main() {
    // Initialize the grid with random values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Run the simulation for 100 generations
    for (int i = 0; i < 100; i++) {
        updateGrid();
        printGrid();
        printf("\n");
    }

    return 0;
}