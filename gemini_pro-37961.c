//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x;
    int y;
} point;

char grid[HEIGHT][WIDTH];

void printGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
}

void updateGrid() {
    char newGrid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int numNeighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 && l == 0) {
                        continue;
                    }
                    if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH && grid[i + k][j + l] == 'x') {
                        numNeighbors++;
                    }
                }
            }
            if (grid[i][j] == 'x') {
                if (numNeighbors == 2 || numNeighbors == 3) {
                    newGrid[i][j] = 'x';
                } else {
                    newGrid[i][j] = ' ';
                }
            } else if (numNeighbors == 3) {
                newGrid[i][j] = 'x';
            } else {
                newGrid[i][j] = ' ';
            }
        }
    }
    memcpy(grid, newGrid, sizeof(grid));
}

int main() {
    // Initialize the grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }

    // Set up the initial pattern
    point glider[] = {
        {1, 0},
        {2, 1},
        {0, 2},
        {1, 2},
        {2, 2}
    };
    for (int i = 0; i < sizeof(glider) / sizeof(glider[0]); i++) {
        grid[glider[i].y][glider[i].x] = 'x';
    }

    // Run the simulation
    while (1) {
        printGrid();
        updateGrid();
        getchar();
    }

    return 0;
}