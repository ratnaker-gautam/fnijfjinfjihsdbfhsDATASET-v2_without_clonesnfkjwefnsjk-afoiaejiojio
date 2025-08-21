//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

typedef struct {
    int grid[HEIGHT][WIDTH];
    int generation;
} GameOfLife;

void initialize(GameOfLife* game) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            game->grid[y][x] = rand() % 2;  // Randomly populate the grid
        }
    }
    game->generation = 0;
}

void printGrid(const GameOfLife* game) {
    printf("\e[1;1H\e[2J"); // Clear the terminal
    printf("Generation: %d\n", game->generation);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf(game->grid[y][x] ? "▒" : " ");
        }
        printf("\n");
    }
}

int countNeighbors(const GameOfLife* game, int y, int x) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dy == 0 && dx == 0) continue; // Skip the cell itself
            int newY = (y + dy + HEIGHT) % HEIGHT;
            int newX = (x + dx + WIDTH) % WIDTH;
            count += game->grid[newY][newX];
        }
    }
    return count;
}

void updateGrid(GameOfLife* game) {
    int newGrid[HEIGHT][WIDTH] = {0};
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int aliveNeighbors = countNeighbors(game, y, x);
            if (game->grid[y][x] == 1) {
                newGrid[y][x] = (aliveNeighbors == 2 || aliveNeighbors == 3) ? 1 : 0;
            } else {
                newGrid[y][x] = (aliveNeighbors == 3) ? 1 : 0;
            }
        }
    }
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            game->grid[y][x] = newGrid[y][x];
        }
    }
    game->generation++;
}

int main() {
    srand(time(0));
    GameOfLife game;
    initialize(&game);

    while (1) {
        printGrid(&game);
        updateGrid(&game);
        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}