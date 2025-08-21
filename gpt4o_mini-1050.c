//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD  ' '

typedef struct {
    char grid[HEIGHT][WIDTH];
    char next[HEIGHT][WIDTH];
} GameOfLife;

void initialize_game(GameOfLife *game) {
    // Fill the grid with dead cells
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            game->grid[i][j] = DEAD;

    // Create a glider
    game->grid[1][2] = ALIVE;
    game->grid[2][3] = ALIVE;
    game->grid[3][1] = ALIVE;
    game->grid[3][2] = ALIVE;
    game->grid[3][3] = ALIVE;
}

void print_game(const GameOfLife *game) {
    system("clear"); // Clear screen for better visualization
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(game->grid[i][j]);
        }
        putchar('\n');
    }
}

int count_alive_neighbors(const GameOfLife *game, int x, int y) {
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if ((dx == 0 && dy == 0) || (x + dx < 0) || (x + dx >= HEIGHT) || (y + dy < 0) || (y + dy >= WIDTH))
                continue;
            count += (game->grid[x + dx][y + dy] == ALIVE);
        }
    }
    return count;
}

void update_game(GameOfLife *game) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = count_alive_neighbors(game, i, j);
            // Apply the rules of the game
            if (game->grid[i][j] == ALIVE) {
                game->next[i][j] = (alive_neighbors == 2 || alive_neighbors == 3) ? ALIVE : DEAD;
            } else {
                game->next[i][j] = (alive_neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
    memcpy(game->grid, game->next, sizeof(game->grid));
}

bool is_empty(const GameOfLife *game) {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            if (game->grid[i][j] == ALIVE) return false;
    return true;
}

void pause_for_a_moment() {
    usleep(300000); // Sleep for 300ms
}

int main() {
    GameOfLife game;
    initialize_game(&game);

    while (true) {
        print_game(&game);
        update_game(&game);
        // Check if the grid is empty
        if (is_empty(&game)) {
            printf("All cells are dead! The end is nigh...\n");
            break;
        }
        pause_for_a_moment();
    }

    return 0;
}