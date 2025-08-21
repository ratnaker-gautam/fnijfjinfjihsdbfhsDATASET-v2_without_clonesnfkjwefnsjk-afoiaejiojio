//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define ROWS 20
#define COLS 40

void initializeGrid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            grid[i][j] = rand() % 2; // Randomly assign 0 or 1
}

void printGrid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", grid[i][j] ? '*' : ' ');
        }
        printf("\n");
    }
}

int countNeighbors(int grid[ROWS][COLS], int x, int y) {
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int newX = x + dx, newY = y + dy;
            if (newX >= 0 && newX < ROWS && newY >= 0 && newY < COLS) {
                count += grid[newX][newY];
            }
        }
    }
    return count;
}

void updateGrid(int grid[ROWS][COLS]) {
    int newGrid[ROWS][COLS] = {0};

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = countNeighbors(grid, i, j);

            // Apply the Game of Life rules
            if (grid[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                newGrid[i][j] = 0; // Cell dies
            } else if (grid[i][j] == 0 && neighbors == 3) {
                newGrid[i][j] = 1; // Cell becomes alive
            } else {
                newGrid[i][j] = grid[i][j]; // Remains the same
            }
        }
    }

    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            grid[i][j] = newGrid[i][j];
}

int main() {
    int grid[ROWS][COLS];
    srand(time(NULL));
    
    initializeGrid(grid);

    while (1) {
        printGrid(grid);
        updateGrid(grid);
        usleep(200000); // Sleep for 200 milliseconds
        printf("\033[H\033[J"); // Clear screen
    }

    return 0;
}