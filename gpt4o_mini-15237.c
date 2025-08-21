//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // for sleep
#include <string.h>

#define WIDTH 20
#define HEIGHT 20

void printGrid(char grid[HEIGHT][WIDTH]) {
    system("clear"); // Clear the console
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int nx = (x + dx + HEIGHT) % HEIGHT;
            int ny = (y + dy + WIDTH) % WIDTH;
            count += (grid[nx][ny] == 'O');
        }
    }
    return count;
}

void updateGrid(char grid[HEIGHT][WIDTH]) {
    char newGrid[HEIGHT][WIDTH];
    memcpy(newGrid, grid, sizeof(newGrid)); // Copy current state to new state

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(grid, i, j);
            if (grid[i][j] == 'O') {
                if (neighbors < 2 || neighbors > 3) // Death 
                    newGrid[i][j] = ' ';
                else // Survive
                    newGrid[i][j] = 'O';
            } else {
                if (neighbors == 3) // Birth
                    newGrid[i][j] = 'O';
            }
        }
    }
    memcpy(grid, newGrid, sizeof(newGrid)); // Update grid reference
}

void initializeGrid(char grid[HEIGHT][WIDTH]) {
    // Initializing Romeo and Juliet Shapes
    memset(grid, ' ', sizeof(char) * HEIGHT * WIDTH);
    grid[9][8] = 'O';
    grid[9][9] = 'O';
    grid[10][8] = 'O';
    grid[10][9] = 'O';
    
    grid[8][11] = 'O';
    grid[9][11] = 'O';
    grid[10][11] = 'O';
    grid[11][11] = 'O';
}

int main() {
    char grid[HEIGHT][WIDTH];
    initializeGrid(grid);

    printf("Oh, star-crossed lovers, behold thy fate!\n");
    printf("The Game of Life unravels as the night unfolds...\n");
    
    for (int generations = 0; generations < 20; generations++) {
        printGrid(grid);
        updateGrid(grid);
        sleep(1); // Pause for a moment to witness the change
    }

    printf("Alas! The love fades, generations perish!\n");
    return 0;
}