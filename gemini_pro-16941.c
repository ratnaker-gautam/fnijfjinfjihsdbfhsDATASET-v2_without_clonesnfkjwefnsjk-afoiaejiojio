//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 24

int grid[HEIGHT][WIDTH];
int nextGrid[HEIGHT][WIDTH];

void initGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
            nextGrid[i][j] = 0;
        }
    }
}

void displayGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(grid[i][j] ? "X" : " ");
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
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH) {
                count += grid[nx][ny];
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
                if (neighbors == 2 || neighbors == 3) {
                    nextGrid[i][j] = 1;
                } else {
                    nextGrid[i][j] = 0;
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
    initGrid();
    displayGrid();
    while (1) {
        updateGrid();
        displayGrid();
        usleep(250000);
    }
    return 0;
}