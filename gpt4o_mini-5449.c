//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20

char grid[HEIGHT][WIDTH];
char tempGrid[HEIGHT][WIDTH];

void initializeGrid() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[i][j] = ' ';
        }
    }
}

void addGlider(int startX, int startY) {
    grid[startY][startX] = 'O';
    grid[startY][startX + 1] = 'O';
    grid[startY][startX + 2] = 'O';
    grid[startY + 1][startX + 2] = 'O';
    grid[startY + 2][startX + 1] = 'O';
}

void displayGrid() {
    system("clear"); // Clear terminal
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if (i == 0 && j == 0) continue;
            int newX = (x + j + WIDTH) % WIDTH;
            int newY = (y + i + HEIGHT) % HEIGHT;
            if (grid[newY][newX] == 'O') count++;
        }
    }
    return count;
}

void updateGrid() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            int neighbors = countNeighbors(j, i);
            if (grid[i][j] == 'O') {
                tempGrid[i][j] = (neighbors < 2 || neighbors > 3) ? ' ' : 'O'; // Death
            } else {
                tempGrid[i][j] = (neighbors == 3) ? 'O' : ' '; // Birth
            }
        }
    }
    memcpy(grid, tempGrid, sizeof(grid)); // Update grid
}

int main() {
    initializeGrid();
    addGlider(1, 1); // Add a glider at position (1, 1)

    while (1) {
        displayGrid();
        updateGrid();
        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}