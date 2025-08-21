//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD '.'

// Function prototypes
void initializeGrid(char grid[HEIGHT][WIDTH]);
void printGrid(char grid[HEIGHT][WIDTH]);
void updateGrid(char grid[HEIGHT][WIDTH]);
int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y);

int main() {
    char grid[HEIGHT][WIDTH];
    int generations;

    // Initialize random seed
    srand(time(NULL));

    // Initialize the grid
    initializeGrid(grid);

    // Get number of generations from the user
    printf("Enter the number of generations: ");
    scanf("%d", &generations);

    for (int gen = 0; gen < generations; gen++) {
        printGrid(grid);
        updateGrid(grid);
        usleep(500000); // Sleep for 0.5 seconds
        printf("\033[%dA", HEIGHT + 1); // Move cursor up for redrawing
    }

    return 0;
}

void initializeGrid(char grid[HEIGHT][WIDTH]) {
    // Initial population by randomly setting alive cells
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() % 2) ? ALIVE : DEAD; 
        }
    }
}

void printGrid(char grid[HEIGHT][WIDTH]) {
    // Clear the console
    printf("\033[H\033[J"); 
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void updateGrid(char grid[HEIGHT][WIDTH]) {
    char newGrid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(grid, i, j);
            if (grid[i][j] == ALIVE) {
                newGrid[i][j] = (neighbors < 2 || neighbors > 3) ? DEAD : ALIVE; // Underpopulation or overpopulation
            } else {
                newGrid[i][j] = (neighbors == 3) ? ALIVE : DEAD; // Reproduction
            }
        }
    }

    // Copy newGrid to the original grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = newGrid[i][j];
        }
    }
}

int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int newX = x + i;
            int newY = y + j;
            // Check for bounds
            if (newX >= 0 && newX < HEIGHT && newY >= 0 && newY < WIDTH) {
                count += (grid[newX][newY] == ALIVE);
            }
        }
    }
    return count;
}