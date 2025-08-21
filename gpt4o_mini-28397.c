//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

void initialize(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = '.'; // Dead cells are represented by '.'
        }
    }

    // Glider pattern
    grid[1][2] = '#';
    grid[2][3] = '#';
    grid[3][1] = '#';
    grid[3][2] = '#';
    grid[3][3] = '#';
}

void printGrid(char grid[HEIGHT][WIDTH]) {
    system("clear"); // Clear the terminal screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH && grid[nx][ny] == '#') {
                count++;
            }
        }
    }
    return count;
}

void updateGrid(char grid[HEIGHT][WIDTH]) {
    char newGrid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(grid, i, j);
            if (grid[i][j] == '#') {
                newGrid[i][j] = (neighbors == 2 || neighbors == 3) ? '#' : '.'; // Survival
            } else {
                newGrid[i][j] = (neighbors == 3) ? '#' : '.'; // Birth
            }
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = newGrid[i][j];
        }
    }
}

int main() {
    char grid[HEIGHT][WIDTH];
    initialize(grid);

    while (1) {
        printGrid(grid);
        updateGrid(grid);
        usleep(200000); // Pause for 200ms
    }

    return 0;
}