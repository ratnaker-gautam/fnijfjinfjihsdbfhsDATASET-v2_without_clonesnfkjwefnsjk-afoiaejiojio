//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25
#define ALIVE 'X'
#define DEAD '.'

typedef struct {
    char grid[HEIGHT][WIDTH];
    bool changed;
} GameOfLife;

// Initialize the game of life grid with a random pattern
void init_game(GameOfLife *game) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            game->grid[i][j] = rand() % 2 == 0 ? ALIVE : DEAD;
        }
    }
}

// Count the number of alive neighbors of a cell
int count_neighbors(GameOfLife *game, int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && game->grid[ny][nx] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

// Update the game of life grid according to the rules
void update_grid(GameOfLife *game) {
    bool changed = false;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(game, j, i);
            if (game->grid[i][j] == ALIVE) {
                if (neighbors < 2 || neighbors > 3) {
                    game->grid[i][j] = DEAD;
                    changed = true;
                }
            } else {
                if (neighbors == 3) {
                    game->grid[i][j] = ALIVE;
                    changed = true;
                }
            }
        }
    }
    game->changed = changed;
}

// Print the game of life grid to the console
void print_grid(GameOfLife *game) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", game->grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    GameOfLife game;
    init_game(&game);

    while (game.changed) {
        update_grid(&game);
        print_grid(&game);
        printf("\n");
    }

    return 0;
}