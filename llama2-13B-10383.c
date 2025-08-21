//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define WINDOW_WIDTH (CELL_SIZE * 10)
#define WINDOW_HEIGHT (CELL_SIZE * 20)

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cells[WINDOW_WIDTH * WINDOW_HEIGHT];
} Game;

void init_game(Game *game) {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            game->cells[i * WINDOW_HEIGHT + j].x = i % 2 == 0 ? 1 : 0;
            game->cells[i * WINDOW_HEIGHT + j].y = j % 2 == 0 ? 1 : 0;
        }
    }
}

void update_game(Game *game) {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            int alive_neighbors = 0;
            int x = game->cells[i * WINDOW_HEIGHT + j].x;
            int y = game->cells[i * WINDOW_HEIGHT + j].y;
            if (x > 0 && game->cells[i * WINDOW_HEIGHT + j - 1].x == 1) alive_neighbors++;
            if (x < WINDOW_WIDTH - 1 && game->cells[i * WINDOW_HEIGHT + j + 1].x == 1) alive_neighbors++;
            if (y > 0 && game->cells[i * WINDOW_HEIGHT + j - WINDOW_HEIGHT].y == 1) alive_neighbors++;
            if (y < WINDOW_HEIGHT - 1 && game->cells[i * WINDOW_HEIGHT + j + WINDOW_HEIGHT].y == 1) alive_neighbors++;
            game->cells[i * WINDOW_HEIGHT + j].x = (x + alive_neighbors) % 2;
        }
    }
}

void draw_game(Game *game) {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (game->cells[i * WINDOW_HEIGHT + j].x == 1) {
                printf("⑀");
            } else {
                printf("⒔");
            }
        }
        printf("\n");
    }
}

int main() {
    Game game;
    init_game(&game);
    update_game(&game);
    draw_game(&game);
    return 0;
}