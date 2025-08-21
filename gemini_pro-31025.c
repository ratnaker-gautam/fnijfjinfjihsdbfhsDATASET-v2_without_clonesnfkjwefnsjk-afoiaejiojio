//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 24

int grid[HEIGHT][WIDTH];
int nextGrid[HEIGHT][WIDTH];

void initGrid() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[i][j] = rand() % 2;
        }
    }
}

void printGrid() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", grid[i][j] ? '■' : ' ');
        }
        putchar('\n');
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    for (int i = x - 1; i <= x + 1; ++i) {
        for (int j = y - 1; j <= y + 1; ++j) {
            if (i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH && !(i == x && j == y)) {
                count += grid[i][j];
            }
        }
    }
    return count;
}

void updateGrid() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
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
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[i][j] = nextGrid[i][j];
        }
    }
}

int main() {
    initGrid();
    printGrid();

    int generations = 100;
    for (int i = 0; i < generations; ++i) {
        updateGrid();
        printGrid();
        putchar('\n');
    }

    free(grid);
    free(nextGrid);

    return 0;
}