//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define ROWS 20
#define COLS 20

void initialize(int grid[ROWS][COLS]) {
    // Initialize the grid with zeros
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void printGrid(int grid[ROWS][COLS]) {
    printf("\033[H\033[J"); // Clear the console
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%s", grid[i][j] ? "■" : " ");
        }
        printf("\n");
    }
}

int countNeighbors(int grid[ROWS][COLS], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int nx = (x + i + ROWS) % ROWS; // Wrap around
            int ny = (y + j + COLS) % COLS; // Wrap around
            count += grid[nx][ny];
        }
    }
    return count;
}

void updateGrid(int grid[ROWS][COLS]) {
    int newGrid[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int liveNeighbors = countNeighbors(grid, i, j);
            if (grid[i][j] == 1) {
                newGrid[i][j] = (liveNeighbors == 2 || liveNeighbors == 3) ? 1 : 0;
            } else {
                newGrid[i][j] = (liveNeighbors == 3) ? 1 : 0;
            }
        }
    }
    memcpy(grid, newGrid, sizeof(newGrid));
}

int main() {
    int grid[ROWS][COLS];
    initialize(grid);

    // Example initial configuration (Glider)
    grid[1][2] = 1;
    grid[2][3] = 1;
    grid[3][1] = 1;
    grid[3][2] = 1;
    grid[3][3] = 1;

    while (1) {
        printGrid(grid);
        updateGrid(grid);
        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}