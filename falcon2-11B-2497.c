//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 50

typedef struct {
    int width;
    int height;
    int grid[MAX_HEIGHT][MAX_WIDTH];
} GameOfLife;

void initGameOfLife(GameOfLife *game) {
    game->width = MAX_WIDTH;
    game->height = MAX_HEIGHT;
    for (int i = 0; i < game->height; i++) {
        for (int j = 0; j < game->width; j++) {
            game->grid[i][j] = 0;
        }
    }
}

void printGameOfLife(GameOfLife *game) {
    for (int i = 0; i < game->height; i++) {
        for (int j = 0; j < game->width; j++) {
            printf("%d ", game->grid[i][j]);
        }
        printf("\n");
    }
}

void stepGameOfLife(GameOfLife *game) {
    int new_grid[MAX_HEIGHT][MAX_WIDTH];
    for (int i = 0; i < game->height; i++) {
        for (int j = 0; j < game->width; j++) {
            int live_neighbors = 0;
            for (int x = i - 1; x <= i + 1; x++) {
                for (int y = j - 1; y <= j + 1; y++) {
                    if (x >= 0 && y >= 0 && x < game->height && y < game->width && game->grid[x][y] == 1) {
                        live_neighbors++;
                    }
                }
            }
            if (game->grid[i][j] == 1) {
                if (live_neighbors < 2 || live_neighbors > 3) {
                    new_grid[i][j] = 0;
                } else {
                    new_grid[i][j] = 1;
                }
            } else {
                if (live_neighbors == 3) {
                    new_grid[i][j] = 1;
                } else {
                    new_grid[i][j] = 0;
                }
            }
        }
    }
    for (int i = 0; i < game->height; i++) {
        for (int j = 0; j < game->width; j++) {
            game->grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    GameOfLife game;
    initGameOfLife(&game);
    printf("Initial grid:\n");
    printGameOfLife(&game);
    for (int i = 0; i < 100; i++) {
        stepGameOfLife(&game);
        printf("Step %d:\n", i);
        printGameOfLife(&game);
    }
    return 0;
}