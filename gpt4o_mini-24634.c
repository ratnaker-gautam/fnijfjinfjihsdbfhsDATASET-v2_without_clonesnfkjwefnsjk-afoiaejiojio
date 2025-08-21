//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    bool grid[HEIGHT][WIDTH];
} GameOfLife;

void initializeGame(GameOfLife *game);
void printGrid(const GameOfLife *game);
void updateGame(GameOfLife *game);
int countNeighbors(const GameOfLife *game, int x, int y);
void clearScreen();

int main() {
    GameOfLife game;
    initializeGame(&game);
    
    // Game loop
    while (true) {
        clearScreen();
        printGrid(&game);
        updateGame(&game);
        usleep(200000); // Sleep for 0.2 seconds
    }
    return 0;
}

void initializeGame(GameOfLife *game) {
    // Set a few initial cells to "alive"
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            game->grid[y][x] = false; // All dead initially
        }
    }

    // Seed with a glider pattern
    game->grid[1][2] = true;
    game->grid[2][3] = true;
    game->grid[3][1] = true;
    game->grid[3][2] = true;
    game->grid[3][3] = true;
}

void printGrid(const GameOfLife *game) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (game->grid[y][x]) {
                printf("O "); // Alive cell
            } else {
                printf(". "); // Dead cell
            }
        }
        printf("\n");
    }
}

void updateGame(GameOfLife *game) {
    bool newGrid[HEIGHT][WIDTH];
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = countNeighbors(game, x, y);
            if (game->grid[y][x]) {
                newGrid[y][x] = (neighbors == 2 || neighbors == 3);
            } else {
                newGrid[y][x] = (neighbors == 3);
            }
        }
    }

    // Copy newGrid into game->grid
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            game->grid[y][x] = newGrid[y][x];
        }
    }
}

int countNeighbors(const GameOfLife *game, int x, int y) {
    int count = 0;
    
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dy == 0 && dx == 0) continue; // Skip the cell itself
            int nx = x + dx;
            int ny = y + dy;

            // Check boundaries
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                count += game->grid[ny][nx];
            }
        }
    }
    return count;
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear screen
}