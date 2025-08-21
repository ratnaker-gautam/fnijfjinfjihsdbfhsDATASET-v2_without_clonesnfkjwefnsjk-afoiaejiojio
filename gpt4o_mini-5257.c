//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20
#define MAX_GENERATIONS 100

typedef struct {
    int grid[HEIGHT][WIDTH];
} GameOfLife;

void initialize_grid(GameOfLife *game) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            game->grid[i][j] = rand() % 2; // Randomly assign each cell
        }
    }
}

void display_grid(GameOfLife *game) {
    system("clear"); // Clear the terminal
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (game->grid[i][j]) {
                printf("■ "); // Cell is alive
            } else {
                printf("□ "); // Cell is dead
            }
        }
        printf("\n");
    }
}

int count_alive_neighbors(GameOfLife *game, int x, int y) {
    int alive_count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int new_x = x + dx;
            int new_y = y + dy;
            if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH) {
                alive_count += game->grid[new_x][new_y];
            }
        }
    }
    return alive_count;
}

void update_grid(GameOfLife *game) {
    GameOfLife new_game = {0}; // Create a new game state

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = count_alive_neighbors(game, i, j);
            if (game->grid[i][j]) {
                // Any live cell with two or three live neighbors survives
                new_game.grid[i][j] = (alive_neighbors == 2 || alive_neighbors == 3) ? 1 : 0;
            } else {
                // Any dead cell with exactly three live neighbors becomes a live cell
                new_game.grid[i][j] = (alive_neighbors == 3) ? 1 : 0;
            }
        }
    }
    
    *game = new_game; // Update the current game state
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    GameOfLife game;
    initialize_grid(&game);

    for (int generation = 0; generation < MAX_GENERATIONS; generation++) {
        display_grid(&game);
        update_grid(&game);
        usleep(500000); // Pause for half a second
    }

    return 0;
}