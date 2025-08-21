//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20

typedef struct {
    int grid[HEIGHT][WIDTH];
} GameOfLife;

void initialize_game(GameOfLife *game) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            game->grid[y][x] = rand() % 2; // Randomly populates the grid
        }
    }
}

void display_game(GameOfLife *game) {
    printf("\033[H\033[J"); // Clear the screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (game->grid[y][x] == 1) {
                printf("■"); // Live cell
            } else {
                printf(" "); // Dead cell
            }
        }
        printf("\n");
    }
}

int count_neighbors(GameOfLife *game, int y, int x) {
    int count = 0;
    for (int ny = -1; ny <= 1; ny++) {
        for (int nx = -1; nx <= 1; nx++) {
            if (ny == 0 && nx == 0) continue; // Skip the cell itself
            int newY = y + ny;
            int newX = x + nx;
            if (newY >= 0 && newY < HEIGHT && newX >= 0 && newX < WIDTH) {
                count += game->grid[newY][newX];
            }
        }
    }
    return count;
}

void update_game(GameOfLife *game) {
    int newGrid[HEIGHT][WIDTH] = {0}; // New grid for the next generation

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int aliveNeighbors = count_neighbors(game, y, x);
            if (game->grid[y][x] == 1) {
                newGrid[y][x] = (aliveNeighbors == 2 || aliveNeighbors == 3) ? 1 : 0;
            } else {
                newGrid[y][x] = (aliveNeighbors == 3) ? 1 : 0;
            }
        }
    }

    memcpy(game->grid, newGrid, sizeof(newGrid)); // Update current grid
}

int main() {
    GameOfLife game;
    initialize_game(&game);

    while (1) {
        display_game(&game);
        update_game(&game);
        usleep(200000); // Delay for visibility
    }
    
    return 0;
}