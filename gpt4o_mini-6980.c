//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define ALIVE 'O'
#define DEAD ' '

void initialize(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 5 == 0) { // Randomly populate cells alive with a 20% chance
                grid[i][j] = ALIVE;
            } else {
                grid[i][j] = DEAD;
            }
        }
    }
}

void display(char grid[HEIGHT][WIDTH]) {
    printf("\033[H\033[J"); // Clear console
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
            int newX = x + i;
            int newY = y + j;
            if (newX >= 0 && newX < HEIGHT && newY >= 0 && newY < WIDTH) {
                if (grid[newX][newY] == ALIVE) {
                    aliveCount++;
                }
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
                newGrid[i][j] = (aliveNeighbors == 2 || aliveNeighbors == 3) ? ALIVE : DEAD;
            } else {
                newGrid[i][j] = (aliveNeighbors == 3) ? ALIVE : DEAD;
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
    
    // Initialize the random number generator
    srand(time(NULL)); 

    // Initialize the grid with random live and dead cells
    initialize(grid);

    // Run the Game of Life for a specified number of generations
    for (int generation = 0; generation < 100; generation++) {
        display(grid);
        updateGrid(grid);
        usleep(200000); // Wait for 200 milliseconds
    }

    return 0;
}