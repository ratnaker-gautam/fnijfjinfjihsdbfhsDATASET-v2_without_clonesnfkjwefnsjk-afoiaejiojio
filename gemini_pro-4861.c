//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 30
#define ALIVE 'O'
#define DEAD ' '

typedef struct {
    char grid[SIZE][SIZE];
    int width;
    int height;
} GameOfLife;

void initGameOfLife(GameOfLife *game, int width, int height) {
    game->width = width;
    game->height = height;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            game->grid[i][j] = DEAD;
        }
    }
}

void printGameOfLife(GameOfLife *game) {
    for (int i = 0; i < game->height; i++) {
        for (int j = 0; j < game->width; j++) {
            printf("%c", game->grid[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(GameOfLife *game, int x, int y) {
    int count = 0;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }

            int nx = x + i;
            int ny = y + j;

            if (nx < 0 || nx >= game->width || ny < 0 || ny >= game->height) {
                continue;
            }

            if (game->grid[ny][nx] == ALIVE) {
                count++;
            }
        }
    }

    return count;
}

void updateGameOfLife(GameOfLife *game) {
    char newGrid[SIZE][SIZE];

    for (int i = 0; i < game->height; i++) {
        for (int j = 0; j < game->width; j++) {
            int neighbors = countNeighbors(game, j, i);

            if (game->grid[i][j] == ALIVE) {
                if (neighbors == 2 || neighbors == 3) {
                    newGrid[i][j] = ALIVE;
                } else {
                    newGrid[i][j] = DEAD;
                }
            } else {
                if (neighbors == 3) {
                    newGrid[i][j] = ALIVE;
                } else {
                    newGrid[i][j] = DEAD;
                }
            }
        }
    }

    for (int i = 0; i < game->height; i++) {
        for (int j = 0; j < game->width; j++) {
            game->grid[i][j] = newGrid[i][j];
        }
    }
}

int main() {
    GameOfLife game;
    initGameOfLife(&game, SIZE, SIZE);

    // Set the initial state of the game
    game.grid[10][10] = ALIVE;
    game.grid[10][11] = ALIVE;
    game.grid[10][12] = ALIVE;
    game.grid[11][11] = ALIVE;

    // Print the initial state of the game
    printGameOfLife(&game);

    // Update the game for 10 generations
    for (int i = 0; i < 10; i++) {
        updateGameOfLife(&game);

        // Print the updated state of the game
        printGameOfLife(&game);
        printf("\n");
    }

    return 0;
}