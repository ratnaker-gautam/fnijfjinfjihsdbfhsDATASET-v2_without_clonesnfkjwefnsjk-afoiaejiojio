//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 50
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD '.'

void initialize(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

void printGrid(char grid[HEIGHT][WIDTH]) {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

int countAliveNeighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int aliveCount = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int ni = x + i, nj = y + j;

            if (ni >= 0 && ni < HEIGHT && nj >= 0 && nj < WIDTH) {
                if (grid[ni][nj] == ALIVE) aliveCount++;
            }
        }
    }
    return aliveCount;
}

void updateGrid(char grid[HEIGHT][WIDTH]) {
    char newGrid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int aliveNeighbors = countAliveNeighbors(grid, i, j);
            if (grid[i][j] == ALIVE) {
                // Alive cell with < 2 or > 3 neighbors dies
                newGrid[i][j] = (aliveNeighbors < 2 || aliveNeighbors > 3) ? DEAD : ALIVE;
            } else {
                // Dead cell with exactly 3 neighbors becomes alive
                newGrid[i][j] = (aliveNeighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
    memcpy(grid, newGrid, sizeof(newGrid));
}

int main() {
    char grid[HEIGHT][WIDTH];
    srand(time(NULL));
    
    initialize(grid);

    while (1) {
        printGrid(grid);
        updateGrid(grid);
        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}